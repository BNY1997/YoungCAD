#ifndef OSGWidget_h__
#define OSGWidget_h__

#include <QPoint>
#include <QOpenGLWidget>
#include <QSurfaceFormat>

#include <osg/ref_ptr>
#include <osg/Node>
#include <osg/Material>
#include <osg/observer_ptr>

#include <osgViewer/GraphicsWindow>
#include <osgViewer/CompositeViewer>

class OSGWidget : public QOpenGLWidget
{
	Q_OBJECT

public:
	enum class StandardView
	{
		Top,
		Bottom,
		Front,
		Back,
		Right,
		Left
	};

	OSGWidget(QWidget* parent = 0,
		Qt::WindowFlags f = 0);

	virtual ~OSGWidget();

	void setSceneData(const osg::ref_ptr<osg::Node>& node);
	void selectModelById(int modelId);
	int selectedModelId() const;
	void setStandardView(StandardView view);
	void centerView();

signals:
	void modelPicked(int modelId);

protected:

	virtual void initializeGL() override;
	virtual void paintGL() override;
	virtual void resizeGL(int width, int height) override;

	virtual void keyPressEvent(QKeyEvent* event);
	virtual void keyReleaseEvent(QKeyEvent* event);

	virtual void mouseMoveEvent(QMouseEvent* event);
	virtual void mousePressEvent(QMouseEvent* event);
	virtual void mouseReleaseEvent(QMouseEvent* event);
	virtual void wheelEvent(QWheelEvent* event);

	virtual bool event(QEvent* event);

private:

	virtual void onHome();
	virtual void onResize(int width, int height);

	// 创建 OSG 图形窗口与视图。必须在 GL 上下文就绪后调用（initializeGL 之后），
	// 因为 GraphicsWindowEmbedded 的构造函数内部会执行 glGetString(GL_VERSION)。
	void createOsgView();

	osgGA::EventQueue* getEventQueue() const;

	osg::ref_ptr<osgViewer::GraphicsWindowEmbedded> graphicsWindow_;
	// CompositeViewer 配合 QOpenGLWidget（FBO 机制）使用。
	// paintGL() 进入时查询 Qt 绑定的 FBO ID，通过 osg::State::setDefaultFboId()
	// 注入 OSG，确保 OSG 渲染到 Qt 的合成帧缓冲而非 framebuffer 0。
	osg::ref_ptr<osgViewer::CompositeViewer> viewer_;

	QPoint selectionStart_;
	QPoint selectionEnd_;

	bool selectionActive_;
	bool selectionFinished_;

	void processSelection();
	int pickModelIdAt(const QPoint& pos) const;
	osg::Node* findNodeByModelId(int modelId) const;
	void applyHighlight(osg::Node* node);
	void clearHighlight();
	osg::observer_ptr<osg::Node> m_sceneContent;

	int m_selectedModelId{ -1 };
	osg::observer_ptr<osg::Node> m_selectedNode;
	osg::ref_ptr<osg::Material> m_previousMaterial;
	bool m_selectedNodeHadMaterial{ false };

	// OSG 的视图创建标志
	bool m_osgViewCreated{ false };
};

#endif
