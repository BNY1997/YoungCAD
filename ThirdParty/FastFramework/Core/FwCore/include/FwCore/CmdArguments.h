#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <vector>

namespace fw {

// Parses argc/argv-style command-line arguments.
// Supports flags (--flag), key-value pairs (--key value or --key=value),
// and positional arguments.
class FWCORE_EXPORT CmdArguments
{
public:
    CmdArguments() = default;
    CmdArguments(int argc, char* argv[]);
    explicit CmdArguments(const std::vector<String>& args);

    void parse(int argc, char* argv[]);
    void parse(const std::vector<String>& args);

    // Returns true if the named flag is present (e.g. "--verbose").
    bool has(const String& name) const noexcept;

    // Returns the value for --name value or --name=value. Returns def if absent.
    String get(const String& name, const String& def = {}) const;

    // Returns all positional (non-flag) arguments.
    std::vector<String> positional() const;

    // Returns the raw argument list as parsed.
    const std::vector<String>& rawArgs() const noexcept { return args_; }

    bool empty() const noexcept { return args_.empty(); }

private:
    std::vector<String> args_;
};

} // namespace fw
