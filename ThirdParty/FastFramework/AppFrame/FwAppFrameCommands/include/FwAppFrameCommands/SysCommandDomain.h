#pragma once
#include <FwCore/CommandSet.h>

namespace fw::appframe {

// Handles the "sys" command domain for framework-level commands.
class SysCommandDomain : public fw::CommandSetInterface {
public:
    fw::String getDomain() const override { return "sys"; }

    bool fire(const fw::String& command,
              const fw::String& /*param*/,
              fw::CommandDriveMode /*driveMode*/) override;

    void getSupportedCommands(std::vector<fw::CommandItem>& cmds) const override;
};

} // namespace fw::appframe
