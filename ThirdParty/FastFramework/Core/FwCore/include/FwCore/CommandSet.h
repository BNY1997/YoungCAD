#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/UiDefinition.h>
#include <vector>
#include <memory>

namespace fw {

// A single entry in a command set declaration.
struct FWCORE_EXPORT CommandItem
{
    String domain;
    String command;
    String description;
    bool   isTransparent = false;    // Can run while another command is active
    std::vector<String> shortCmds;  // CAD-style short command aliases
};

// Interface implemented by any class that can handle a command domain.
class FWCORE_EXPORT CommandSetInterface
{
public:
    virtual ~CommandSetInterface() = default;

    // The command domain this object handles (e.g. "workspace", "file").
    virtual String getDomain() const = 0;

    // Called before fire() to allow pre-processing or cancellation.
    // Return false to prevent the command from firing.
    virtual bool preFire(const String& command,
                         const String& param,
                         CommandDriveMode driveMode);

    // Execute a command. Returns true if the command was handled.
    virtual bool fire(const String& command,
                      const String& param,
                      CommandDriveMode driveMode) = 0;

    // Fill cmdsCanDo with commands this object currently supports.
    virtual void getSupportedCommands(std::vector<CommandItem>& cmdsCanDo) const = 0;

    // Optional: query command UI state (enable/checked/transparent).
    virtual void getCommandStatus(const String& command,
                                  bool& enable,
                                  bool& checked,
                                  bool& transparent) const;
};

// Central command dispatcher.
// Maintains a list of registered CommandSetInterface objects.
class FWCORE_EXPORT CommandSetManager
{
public:
    static CommandSetManager& instance();

    // Register a command object. autoGc=true: manager owns lifetime.
    bool registerCommandObject(CommandSetInterface* obj, bool autoGc = false);
    bool unregisterCommandObject(CommandSetInterface* obj);

    // Fire a command by domain + name. Returns true if handled.
    bool fire(const String& domain,
              const String& command,
              const String& param,
              CommandDriveMode driveMode = CommandDriveMode::Gui);

    // Query command status.
    void getCommandStatus(const String& domain,
                          const String& command,
                          bool& enable,
                          bool& checked,
                          bool& transparent) const;

    // Returns all currently supported commands across all registered objects.
    std::vector<CommandItem> allSupportedCommands() const;

private:
    CommandSetManager();
    ~CommandSetManager();

    class Impl;
    std::unique_ptr<Impl> impl_;
};

// Builder for constructing framework command strings and parsing them.
// Command string format: "domain.command.0|param1|param2"
//                         "domain.command.1|param1|param2"  (1 = transparent)
class FWCORE_EXPORT CommandBuilder
{
public:
    // Merge domain + command + transparent flag into a command string.
    static String mergeCommandString(const String& domain,
                                     const String& command,
                                     bool transparent = false);

    // Merge domain and command only (no params, no transparent flag).
    static String mergeDomainAndCmd(const String& domain, const String& command);

    // Parse a command string into its components. Returns false on failure.
    static bool parseCommand(const String& text,
                             String& domain,
                             String& command,
                             bool&   transparent,
                             std::vector<String>& params);
};

} // namespace fw
