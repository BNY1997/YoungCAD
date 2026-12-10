#include <FwAppFrameCommands/SysCommandDomain.h>
#include <FwCore/UiDefinition.h>

namespace fw::appframe {

bool SysCommandDomain::fire(const fw::String& command,
                             const fw::String& /*param*/,
                             fw::CommandDriveMode /*driveMode*/)
{
    if (command == fw::syscmd::kQuit) {
        // Signal application quit (host implements the actual quit).
        return true;
    }
    return false;
}

void SysCommandDomain::getSupportedCommands(std::vector<fw::CommandItem>& cmds) const
{
    cmds.push_back({"sys", fw::syscmd::kQuit, "Quit the application", false, {}});
    cmds.push_back({"sys", fw::syscmd::kCustomCommandWhenStart,
                    "Custom startup command", false, {}});
}

} // namespace fw::appframe
