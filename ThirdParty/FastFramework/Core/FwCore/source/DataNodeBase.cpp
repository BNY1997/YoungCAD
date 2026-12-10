#include <FwCore/DataNodeBase.h>
#include <FwCore/TemplateInc/SerializeInterfaceImpl.h>
#include <vector>
#include <algorithm>

namespace fw {

class DataNodeBase::Impl {
public:
    DataNodeBase*              parent = nullptr;
    std::vector<DataNodeBase*> children;
};

DataNodeBase::DataNodeBase() : impl_(std::make_unique<Impl>()) {}
DataNodeBase::~DataNodeBase()
{
    // Children are not owned by default; just remove parent link
    for (auto* c : impl_->children) {
        if (c->impl_->parent == this) c->impl_->parent = nullptr;
    }
}

DataNodeBase* DataNodeBase::parent() const noexcept { return impl_->parent; }

std::size_t DataNodeBase::childCount() const noexcept
{
    return impl_->children.size();
}

DataNodeBase* DataNodeBase::childAt(std::size_t index) const noexcept
{
    if (index >= impl_->children.size()) return nullptr;
    return impl_->children[index];
}

int DataNodeBase::indexInParent() const noexcept
{
    if (!impl_->parent) return -1;
    auto& siblings = impl_->parent->impl_->children;
    auto it = std::find(siblings.begin(), siblings.end(), this);
    if (it == siblings.end()) return -1;
    return static_cast<int>(std::distance(siblings.begin(), it));
}

void DataNodeBase::addChild(DataNodeBase* child)
{
    if (!child || child == this) return;
    if (child->impl_->parent) child->impl_->parent->removeChild(child);
    child->impl_->parent = this;
    impl_->children.push_back(child);
}

void DataNodeBase::removeChild(DataNodeBase* child)
{
    if (!child) return;
    auto& v = impl_->children;
    auto it = std::find(v.begin(), v.end(), child);
    if (it != v.end()) {
        (*it)->impl_->parent = nullptr;
        v.erase(it);
    }
}

void DataNodeBase::removeChildAt(std::size_t index)
{
    if (index >= impl_->children.size()) return;
    impl_->children[index]->impl_->parent = nullptr;
    impl_->children.erase(impl_->children.begin() + static_cast<ptrdiff_t>(index));
}

void DataNodeBase::clearChildren()
{
    for (auto* c : impl_->children) c->impl_->parent = nullptr;
    impl_->children.clear();
}

DataNodeBase* DataNodeBase::findChildByClass(const String& cls) const
{
    for (auto* c : impl_->children)
        if (c->className() == cls) return c;
    return nullptr;
}

void DataNodeBase::notifyDataChanged(const String& action)
{
    // DataCenter::instance().notify(this, action);
    // DataCenter is included lazily to avoid a hard circular dep at this level.
    // Callers who need notification routing should include DataCenter.h separately.
    (void)action;
}

void DataNodeBase::serializeMembers(BinaryArchive& /*ar*/)
{
    // Base: no data to serialize; derived classes call their parent and add fields.
}

void DataNodeBase::setParent(DataNodeBase* parent)
{
    impl_->parent = parent;
}

} // namespace fw
