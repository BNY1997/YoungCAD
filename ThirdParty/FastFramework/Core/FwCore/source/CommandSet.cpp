#include <FwCore/CommandSet.h>
#include <FwCore/BehaviorCollector.h>
#include <vector>
#include <algorithm>
#include <mutex>
#include <memory>

namespace fw {

// ── CommandSetInterface defaults ──────────────────────────────────────────────

bool CommandSetInterface::preFire(const String&, const String&, CommandDriveMode) { return true; }

void CommandSetInterface::getCommandStatus(const String&, bool& enable,
                                            bool& checked, bool& transparent) const
{
    enable = true; checked = false; transparent = false;
}

// ── CommandSetManager ─────────────────────────────────────────────────────────

class CommandSetManager::Impl {
public:
    struct Entry { CommandSetInterface* obj; bool autoGc; };
    std::vector<Entry>  entries;
    mutable std::mutex  mutex;
};

CommandSetManager::CommandSetManager()  : impl_(std::make_unique<Impl>()) {}
CommandSetManager::~CommandSetManager()
{
    for (auto& e : impl_->entries)
        if (e.autoGc) delete e.obj;
}

CommandSetManager& CommandSetManager::instance()
{
    static CommandSetManager inst;
    return inst;
}

bool CommandSetManager::registerCommandObject(CommandSetInterface* obj, bool autoGc)
{
    if (!obj) return false;
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->entries.push_back({obj, autoGc});
    return true;
}

bool CommandSetManager::unregisterCommandObject(CommandSetInterface* obj)
{
    std::lock_guard<std::mutex> lock(impl_->mutex);
    auto it = std::find_if(impl_->entries.begin(), impl_->entries.end(),
                           [obj](const auto& e) { return e.obj == obj; });
    if (it == impl_->entries.end()) return false;
    if (it->autoGc) delete it->obj;
    impl_->entries.erase(it);
    return true;
}

bool CommandSetManager::fire(const String& domain, const String& command,
                              const String& param, CommandDriveMode driveMode)
{
    FW_BEHAVIOR_SCOPE_WITH_ATTRS(
        CommandBuilder::mergeDomainAndCmd(domain, command),
        fw::BehaviorCategory::Command,
        (fw::BehaviorScope::Attributes{{"param", param}}));

    std::lock_guard<std::mutex> lock(impl_->mutex);
    for (auto& e : impl_->entries) {
        if (e.obj->getDomain() == domain) {
            if (!e.obj->preFire(command, param, driveMode)) return false;
            if (e.obj->fire(command, param, driveMode)) return true;
        }
    }
    return false;
}

void CommandSetManager::getCommandStatus(const String& domain, const String& command,
                                          bool& enable, bool& checked,
                                          bool& transparent) const
{
    enable = true; checked = false; transparent = false;
    std::lock_guard<std::mutex> lock(impl_->mutex);
    for (const auto& e : impl_->entries) {
        if (e.obj->getDomain() == domain) {
            e.obj->getCommandStatus(command, enable, checked, transparent);
            return;
        }
    }
}

std::vector<CommandItem> CommandSetManager::allSupportedCommands() const
{
    std::vector<CommandItem> all;
    std::lock_guard<std::mutex> lock(impl_->mutex);
    for (const auto& e : impl_->entries)
        e.obj->getSupportedCommands(all);
    return all;
}

// ── CommandBuilder ────────────────────────────────────────────────────────────

String CommandBuilder::mergeCommandString(const String& domain,
                                           const String& command,
                                           bool transparent)
{
    return domain + "." + command + "." + (transparent ? "1" : "0");
}

String CommandBuilder::mergeDomainAndCmd(const String& domain, const String& command)
{
    return domain + "." + command;
}

bool CommandBuilder::parseCommand(const String& text,
                                   String& domain,
                                   String& command,
                                   bool& transparent,
                                   std::vector<String>& params)
{
    // Format: "domain.command.T|param1|param2..."
    // or just "domain.command" (no transparent flag, no params)
    domain = {}; command = {}; transparent = false; params = {};
    if (text.empty()) return false;

    // Split by '|' first to separate params
    auto parts = text.split("|");
    if (parts.empty()) return false;

    String cmdPart = parts[0].trimmed();
    for (std::size_t i = 1; i < parts.size(); ++i)
        params.push_back(parts[i]);

    // Split cmdPart by '.'
    auto dotParts = cmdPart.split(".");
    if (dotParts.size() < 2) return false;

    domain  = dotParts[0].trimmed();
    command = dotParts[1].trimmed();
    if (dotParts.size() >= 3)
        transparent = dotParts[2].trimmed() == "1";

    return !domain.empty() && !command.empty();
}

} // namespace fw
