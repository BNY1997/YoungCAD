#include "OSGWidget.h"
#include "PickHandler.h"

#include <osg/Camera>
#include <osg/Node>

#include <osg/DisplaySettings>
#include <osg/LightModel>
#include <osg/Light>
#include <osg/LightSource>
#include <osg/Material>
#include <osg/StateSet>

#include <osgDB/WriteFile>

#include <osgGA/EventQueue>
#include <osgGA/CameraManipulator>
#include <osgGA/TrackballManipulator>

#include <osgUtil/IntersectionVisitor>
#include <osgUtil/LineSegmentIntersector>
#include <osgUtil/PolytopeIntersector>

#include <osgViewer/View>
#include <osgViewer/ViewerEventHandlers>

#include <cassert>

#include <algorithm>

#include <stdexcept>
#include <vector>

#include <QDebug>
#include <QKeyEvent>
#include <QPainter>
#include <QWheelEvent>
#include <QTimer>
#include <QFile>

namespace
{
	osg::Vec3d safeSceneCenter(osg::Node* node)
	{
		if (!node)
			return osg::Vec3d(0.0, 0.0, 0.0);
		const osg::BoundingSphere bs = node->getBound();
		return bs.valid() ? bs.center() : osg::Vec3d(0.0, 0.0, 0.0);
	}

	double safeSceneRadius(osg::Node* node)
	{
		if (!node)
			return 10.0;
		const osg::BoundingSphere bs = node->getBound();
		if (!bs.valid() || bs.radius() <= 1e-6)
			return 10.0;
		return bs.radius();
	}

osg::Node* findByModelIdRecursive(osg::Node* node, int modelId)
{
	if (!node)
		return nullptr;

	int currentId = -1;
	if (node->getUserValue("modelId", currentId) && currentId == modelId)
		return node;

	osg::Group* group = node->asGroup();
	if (!group)
		return nullptr;

	for (unsigned int i = 0; i < group->getNumChildren(); ++i)
	{
		if (osg::Node* found = findByModelIdRecursive(group->getChild(i), modelId))
			return found;
	}

	return nullptr;
}

#ifdef WITH_SELECTION_PROCESSING
	QRect makeRectangle(const QPoint& first, const QPoint& second)
	{
		// Relative to the first point, the second point may be in either one of the
		// four quadrants of an Euclidean coordinate system.
		//
		// We enumerate them in counter-clockwise order, starting from the lower-right
		// quadrant that corresponds to the default case:
		//
		//            |
		//       (3)  |  (4)
		//            |
		//     -------|-------
		//            |
		//       (2)  |  (1)
		//            |

		if (second.x() >= first.x() && second.y() >= first.y())
			return QRect(first, second);
		else if (second.x() < first.x() && second.y() >= first.y())
			return QRect(QPoint(second.x(), first.y()), QPoint(first.x(), second.y()));
		else if (second.x() < first.x() && second.y() < first.y())
			return QRect(second, first);
		else if (second.x() >= first.x() && second.y() < first.y())
			return QRect(QPoint(first.x(), second.y()), QPoint(second.x(), first.y()));

		// Should never reach that point...
		return QRect();
	}
#endif

}

OSGWidget::OSGWidget(QWidget* parent,
	Qt::WindowFlags f)
	: QOpenGLWidget(parent, f)
	, selectionActive_(false)
	, selectionFinished_(true)
{
	// QSurfaceFormat 替代已废弃的 QGLFormat。
	QSurfaceFormat fmt;
	fmt.setDepthBufferSize(24);
	fmt.setStencilBufferSize(8);
	fmt.setSwapBehavior(QSurfaceFormat::DoubleBuffer);
	this->setFormat(fmt);

	osg::DisplaySettings::instance()->setNumMultiSamples(1);

	this->setFocusPolicy(Qt::StrongFocus);
	this->setMinimumSize(100, 100);
	this->setMouseTracking(true);
}

void OSGWidget::createOsgView()
{
	if (graphicsWindow_.valid())
		return;

	// 此刻 QGLWidget 的 GL 上下文已就绪（initializeGL 里），
	// 可安全构造 GraphicsWindowEmbedded。
	graphicsWindow_ = new osgViewer::GraphicsWindowEmbedded(
		this->x(), this->y(), this->width(), this->height());

	const float aspectRatio =
		static_cast<float>(this->width()) / static_cast<float>(std::max(1, this->height()));
	const auto pixelRatio = this->devicePixelRatio();

	osg::Camera* camera = new osg::Camera;
	camera->setViewport(0, 0, this->width() * pixelRatio, this->height() * pixelRatio);
	camera->setClearColor(osg::Vec4(1.f, 1.f, 1.f, 1.f)); // White background
	camera->setProjectionMatrixAsPerspective(30.f, aspectRatio, 1.f, 1000.f);
	camera->setGraphicsContext(graphicsWindow_);

	osg::StateSet* stateSet = camera->getOrCreateStateSet();

	// 1. Light Model (Global Atmosphere/Ambient Light)
	osg::ref_ptr<osg::LightModel> lightModel = new osg::LightModel();
	lightModel->setAmbientIntensity(osg::Vec4(0.4f, 0.4f, 0.4f, 1.0f));
	lightModel->setTwoSided(true);
	lightModel->setLocalViewer(true);
	stateSet->setAttributeAndModes(lightModel, osg::StateAttribute::ON);

	// 2. Main Light (Directional Key Light)
	osg::ref_ptr<osg::Light> light = new osg::Light;
	light->setLightNum(0);
	light->setPosition(osg::Vec4(1.0f, 1.0f, 1.0f, 0.0f));
	light->setDiffuse(osg::Vec4(0.8f, 0.8f, 0.8f, 1.0f));
	light->setSpecular(osg::Vec4(0.5f, 0.5f, 0.5f, 1.0f));
	light->setAmbient(osg::Vec4(0.2f, 0.2f, 0.2f, 1.0f));
	stateSet->setAttributeAndModes(light, osg::StateAttribute::ON);

	stateSet->setMode(GL_LIGHTING, osg::StateAttribute::ON);
	stateSet->setMode(GL_LIGHT0, osg::StateAttribute::ON);
	stateSet->setMode(GL_DEPTH_TEST, osg::StateAttribute::ON);
	stateSet->setMode(GL_NORMALIZE, osg::StateAttribute::ON);
	stateSet->setMode(GL_MULTISAMPLE, osg::StateAttribute::ON);

	// 创建 CompositeViewer 并立即 SingleThreaded
	viewer_ = new osgViewer::CompositeViewer;
	viewer_->setThreadingModel(osgViewer::CompositeViewer::SingleThreaded);

	osgViewer::View* view = new osgViewer::View;
	view->setCamera(camera);
	view->setLightingMode(osg::View::NO_LIGHT);

#ifdef WITH_PICK_HANDLER
	view->addEventHandler(new PickHandler(this->devicePixelRatio()));
#endif

	osgGA::TrackballManipulator* manipulator = new osgGA::TrackballManipulator;
	manipulator->setAllowThrow(false);
	view->setCameraManipulator(manipulator);

	viewer_->addView(view);
	viewer_->realize();

	// 若在创建视图前已设置过场景数据，此处补挂
	if (m_sceneContent.valid())
	{
		view->setSceneData(m_sceneContent.get());
		view->home();
	}

	m_osgViewCreated = true;
}

OSGWidget::~OSGWidget()
{
}

void OSGWidget::initializeGL()
{
	// 此时 QGLWidget 已创建并激活 GL 上下文
	createOsgView();
}

void OSGWidget::paintGL()
{
	if (!viewer_.valid())
		createOsgView();

	if (!viewer_.valid())
		return;

	// QOpenGLWidget 在进入 paintGL() 前已绑定自己的 FBO。
	// 查询当前绑定的 FBO ID，注入 OSG，使其渲染到该 FBO 而非 framebuffer 0。
	GLint fboId = 0;
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &fboId);
	if (graphicsWindow_.valid())
		graphicsWindow_->setDefaultFboId(static_cast<GLuint>(fboId));

	viewer_->frame();
}

void OSGWidget::resizeGL(int width, int height)
{
	if (!graphicsWindow_.valid())
		return;

	this->getEventQueue()->windowResize(this->x(), this->y(), width, height);
	graphicsWindow_->resized(this->x(), this->y(), width, height);

	this->onResize(width, height);
}

void OSGWidget::keyPressEvent(QKeyEvent* event)
{
	QString keyString = event->text();
	const char* keyData = keyString.toLocal8Bit().data();

	if (event->key() == Qt::Key_S)
	{
#ifdef WITH_SELECTION_PROCESSING
		selectionActive_ = !selectionActive_;
#endif

		// Further processing is required for the statistics handler here, so we do
		// not return right away.
	}
	else if (event->key() == Qt::Key_D)
	{
		if (viewer_.valid() && viewer_->getView(0) && viewer_->getView(0)->getSceneData())
			osgDB::writeNodeFile(*viewer_->getView(0)->getSceneData(), "/tmp/sceneGraph.osg");

		return;
	}
	else if (event->key() == Qt::Key_H)
	{
		this->onHome();
		return;
	}

	this->getEventQueue()->keyPress(osgGA::GUIEventAdapter::KeySymbol(*keyData));
}

void OSGWidget::keyReleaseEvent(QKeyEvent* event)
{
	QString keyString = event->text();
	const char* keyData = keyString.toLocal8Bit().data();

	this->getEventQueue()->keyRelease(osgGA::GUIEventAdapter::KeySymbol(*keyData));
}

void OSGWidget::mouseMoveEvent(QMouseEvent* event)
{
	// Note that we have to check the buttons mask in order to see whether the
	// left button has been pressed. A call to `button()` will only result in
	// `Qt::NoButton` for mouse move events.
	if (selectionActive_ && event->buttons() & Qt::LeftButton)
	{
		selectionEnd_ = event->pos();

		// Ensures that new paint events are created while the user moves the
		// mouse.
		this->update();
	}
	else
	{
		auto pixelRatio = this->devicePixelRatio();

		this->getEventQueue()->mouseMotion(static_cast<float>(event->x() * pixelRatio),
			static_cast<float>(event->y() * pixelRatio));
	}
}

void OSGWidget::mousePressEvent(QMouseEvent* event)
{
	// Selection processing
	if (selectionActive_ && event->button() == Qt::LeftButton)
	{
		selectionStart_ = event->pos();
		selectionEnd_ = selectionStart_; // Deletes the old selection
		selectionFinished_ = false;           // As long as this is set, the rectangle will be drawn
	}

	// Normal processing
	else
	{
		// 1 = left mouse button
		// 2 = middle mouse button
		// 3 = right mouse button

		unsigned int button = 0;

		switch (event->button())
		{
		case Qt::LeftButton:
			button = 1;
			break;

		case Qt::MiddleButton:
			button = 2;
			break;

		case Qt::RightButton:
			button = 3;
			break;

		default:
			break;
		}

		auto pixelRatio = this->devicePixelRatio();

		this->getEventQueue()->mouseButtonPress(static_cast<float>(event->x() * pixelRatio),
			static_cast<float>(event->y() * pixelRatio),
			button);
	}
}

void OSGWidget::mouseReleaseEvent(QMouseEvent* event)
{
	// Selection processing: Store end position and obtain selected objects
	// through polytope intersection.
	if (selectionActive_ && event->button() == Qt::LeftButton)
	{
		selectionEnd_ = event->pos();
		selectionFinished_ = true; // Will force the painter to stop drawing the
		// selection rectangle

		this->processSelection();
	}

	// Normal processing
	else
	{
		// 1 = left mouse button
		// 2 = middle mouse button
		// 3 = right mouse button

		unsigned int button = 0;

		switch (event->button())
		{
		case Qt::LeftButton:
			button = 1;
			break;

		case Qt::MiddleButton:
			button = 2;
			break;

		case Qt::RightButton:
			button = 3;
			break;

		default:
			break;
		}

		auto pixelRatio = this->devicePixelRatio();

		this->getEventQueue()->mouseButtonRelease(static_cast<float>(pixelRatio * event->x()),
			static_cast<float>(pixelRatio * event->y()),
			button);

		if (event->button() == Qt::LeftButton)
		{
			const int pickedModelId = pickModelIdAt(event->pos());
			selectModelById(pickedModelId);
			emit modelPicked(pickedModelId);
		}
	}
}

void OSGWidget::wheelEvent(QWheelEvent* event)
{
	// Ignore wheel events as long as the selection is active.
	if (selectionActive_)
		return;

	event->accept();
	int delta = event->angleDelta().y();

	osgGA::GUIEventAdapter::ScrollingMotion motion = delta > 0 ? osgGA::GUIEventAdapter::SCROLL_UP
		: osgGA::GUIEventAdapter::SCROLL_DOWN;

	this->getEventQueue()->mouseScroll(motion);
}

bool OSGWidget::event(QEvent* event)
{
	bool handled = QOpenGLWidget::event(event);

	// This ensures that the OSG widget is always going to be repainted after the
	// user performed some interaction. Doing this in the event handler ensures
	// that we don't forget about some event and prevents duplicate code.
	switch (event->type())
	{
	case QEvent::KeyPress:
	case QEvent::KeyRelease:
	case QEvent::MouseButtonDblClick:
	case QEvent::MouseButtonPress:
	case QEvent::MouseButtonRelease:
	case QEvent::MouseMove:
	case QEvent::Wheel:
		this->update();
		break;

	default:
		break;
	}

	return handled;
}

void OSGWidget::onHome()
{
	if (!viewer_.valid())
		return;

	osgViewer::View* view = viewer_->getView(0);
	if (!view)
		return;

	view->home();
}

void OSGWidget::onResize(int width, int height)
{
	if (!viewer_.valid() || !viewer_->getView(0) || !viewer_->getView(0)->getCamera())
		return; // 视图尚未创建

	auto pixelRatio = this->devicePixelRatio();

	viewer_->getView(0)->getCamera()->setViewport(0, 0, width * pixelRatio, height * pixelRatio);
}

osgGA::EventQueue* OSGWidget::getEventQueue() const
{
	if (!graphicsWindow_.valid())
		return nullptr; // 视图尚未创建

	osgGA::EventQueue* eventQueue = graphicsWindow_->getEventQueue();

	if (eventQueue)
		return eventQueue;
	else
		throw std::runtime_error("Unable to obtain valid event queue");
}

void OSGWidget::processSelection()
{
#ifdef WITH_SELECTION_PROCESSING
	QRect selectionRectangle = makeRectangle(selectionStart_, selectionEnd_);
	auto widgetHeight = this->height();
	auto pixelRatio = this->devicePixelRatio();

	double xMin = selectionRectangle.left();
	double xMax = selectionRectangle.right();
	double yMin = widgetHeight - selectionRectangle.bottom();
	double yMax = widgetHeight - selectionRectangle.top();

	xMin *= pixelRatio;
	yMin *= pixelRatio;
	xMax *= pixelRatio;
	yMax *= pixelRatio;

	osgUtil::PolytopeIntersector* polytopeIntersector
		= new osgUtil::PolytopeIntersector(osgUtil::PolytopeIntersector::WINDOW,
			xMin, yMin,
			xMax, yMax);

	// This limits the amount of intersections that are reported by the
	// polytope intersector. Using this setting, a single drawable will
	// appear at most once while calculating intersections. This is the
	// preferred and expected behaviour.
	polytopeIntersector->setIntersectionLimit(osgUtil::Intersector::LIMIT_ONE_PER_DRAWABLE);

	osgUtil::IntersectionVisitor iv(polytopeIntersector);

	if (viewer_.valid() && viewer_->getView(0) && viewer_->getView(0)->getCamera())
	{
		viewer_->getView(0)->getCamera()->accept(iv);

		if (polytopeIntersector->containsIntersections())
		{
			auto intersections = polytopeIntersector->getIntersections();

			for (auto&& intersection : intersections)
				qDebug() << "Selected a drawable:" << QString::fromStdString(intersection.drawable->getName());
		}
	}
#endif
}

void OSGWidget::setSceneData(const osg::ref_ptr<osg::Node>& node)
{
	if (!node)
		return;

	m_sceneContent = node.get();

	// viewer_ 可能尚未创建，此时仅保存 m_sceneContent，
	// createOsgView() 里会补挂场景数据。
	if (!viewer_.valid())
	{
		this->update();
		return;
	}

	osgViewer::View* view = viewer_->getView(0);
	if (view)
	{
		view->setSceneData(node.get());
		view->home();
	}

	this->update();
}

void OSGWidget::setStandardView(StandardView viewType)
{
	if (!viewer_.valid() || !viewer_->getView(0))
		return;

	osgViewer::View* view = viewer_->getView(0);

	osg::Node* target = m_sceneContent.valid() ? m_sceneContent.get() : view->getSceneData();
	const osg::Vec3d center = safeSceneCenter(target);
	const double radius = safeSceneRadius(target);
	const double distance = radius * 2.5;

	osg::Vec3d eye = center + osg::Vec3d(0.0, -distance, 0.0);
	osg::Vec3d up(0.0, 0.0, 1.0);

	switch (viewType)
	{
	case StandardView::Top:
		eye = center + osg::Vec3d(0.0, 0.0, distance);
		up = osg::Vec3d(0.0, 1.0, 0.0);
		break;
	case StandardView::Bottom:
		eye = center + osg::Vec3d(0.0, 0.0, -distance);
		up = osg::Vec3d(0.0, 1.0, 0.0);
		break;
	case StandardView::Front:
		eye = center + osg::Vec3d(0.0, -distance, 0.0);
		up = osg::Vec3d(0.0, 0.0, 1.0);
		break;
	case StandardView::Back:
		eye = center + osg::Vec3d(0.0, distance, 0.0);
		up = osg::Vec3d(0.0, 0.0, 1.0);
		break;
	case StandardView::Right:
		eye = center + osg::Vec3d(distance, 0.0, 0.0);
		up = osg::Vec3d(0.0, 0.0, 1.0);
		break;
	case StandardView::Left:
		eye = center + osg::Vec3d(-distance, 0.0, 0.0);
		up = osg::Vec3d(0.0, 0.0, 1.0);
		break;
	}

	osgGA::CameraManipulator* manipulator = view->getCameraManipulator();
	if (manipulator)
	{
		manipulator->setHomePosition(eye, center, up, false);
		view->home();
	}
	else if (view->getCamera())
	{
		view->getCamera()->setViewMatrixAsLookAt(eye, center, up);
	}

	this->update();
}

void OSGWidget::centerView()
{
	onHome();
	this->update();
}

void OSGWidget::selectModelById(int modelId)
{
	if (modelId == m_selectedModelId)
		return;

	clearHighlight();

	if (modelId < 0)
	{
		m_selectedModelId = -1;
		this->update();
		return;
	}

	osg::Node* node = findNodeByModelId(modelId);
	if (!node)
	{
		m_selectedModelId = -1;
		this->update();
		return;
	}

	applyHighlight(node);
	m_selectedModelId = modelId;
	this->update();
}

int OSGWidget::selectedModelId() const
{
	return m_selectedModelId;
}

int OSGWidget::pickModelIdAt(const QPoint& pos) const
{
	if (!viewer_.valid() || !viewer_->getView(0))
		return -1;

	osgViewer::View* view = viewer_->getView(0);

	osgUtil::LineSegmentIntersector::Intersections intersections;
	const auto pixelRatio = this->devicePixelRatio();
	if (!view->computeIntersections(pos.x() * pixelRatio, pos.y() * pixelRatio, intersections))
		return -1;

	for (const auto& intersection : intersections)
	{
		const auto& nodePath = intersection.nodePath;
		for (auto it = nodePath.rbegin(); it != nodePath.rend(); ++it)
		{
			int modelId = -1;
			if ((*it)->getUserValue("modelId", modelId))
				return modelId;
		}
	}

	return -1;
}

osg::Node* OSGWidget::findNodeByModelId(int modelId) const
{
	return findByModelIdRecursive(m_sceneContent.get(), modelId);
}

void OSGWidget::applyHighlight(osg::Node* node)
{
	if (!node)
		return;

	osg::StateSet* stateSet = node->getOrCreateStateSet();
	auto* oldMaterial = dynamic_cast<osg::Material*>(stateSet->getAttribute(osg::StateAttribute::MATERIAL));
	m_selectedNodeHadMaterial = (oldMaterial != nullptr);
	m_previousMaterial = oldMaterial;

	osg::ref_ptr<osg::Material> selectedMaterial = new osg::Material;
	selectedMaterial->setDiffuse(osg::Material::FRONT_AND_BACK, osg::Vec4(1.0f, 0.85f, 0.2f, 1.0f));
	selectedMaterial->setAmbient(osg::Material::FRONT_AND_BACK, osg::Vec4(0.55f, 0.45f, 0.1f, 1.0f));
	selectedMaterial->setSpecular(osg::Material::FRONT_AND_BACK, osg::Vec4(0.2f, 0.2f, 0.2f, 1.0f));
	selectedMaterial->setShininess(osg::Material::FRONT_AND_BACK, 32.0f);

	stateSet->setAttributeAndModes(selectedMaterial, osg::StateAttribute::ON | osg::StateAttribute::OVERRIDE);
	m_selectedNode = node;
}

void OSGWidget::clearHighlight()
{
	osg::Node* node = m_selectedNode.get();
	if (!node)
		return;

	osg::StateSet* stateSet = node->getOrCreateStateSet();
	if (m_selectedNodeHadMaterial && m_previousMaterial.valid())
	{
		stateSet->setAttributeAndModes(m_previousMaterial.get(), osg::StateAttribute::ON);
	}
	else
	{
		stateSet->removeAttribute(osg::StateAttribute::MATERIAL);
	}

	m_selectedNode = nullptr;
	m_previousMaterial = nullptr;
	m_selectedNodeHadMaterial = false;
}

