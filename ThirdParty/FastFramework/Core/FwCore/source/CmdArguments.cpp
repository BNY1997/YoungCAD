#include <FwCore/CmdArguments.h>

namespace fw {

CmdArguments::CmdArguments(int argc, char* argv[])
{
    parse(argc, argv);
}

CmdArguments::CmdArguments(const std::vector<String>& args)
{
    parse(args);
}

void CmdArguments::parse(int argc, char* argv[])
{
    std::vector<String> v;
    for (int i = 1; i < argc; ++i) // skip program name
        v.emplace_back(argv[i]);
    parse(v);
}

void CmdArguments::parse(const std::vector<String>& args)
{
    args_ = args;
}

bool CmdArguments::has(const String& name) const noexcept
{
    for (const auto& a : args_)
        if (a == name) return true;
    return false;
}

String CmdArguments::get(const String& name, const String& def) const
{
    for (std::size_t i = 0; i < args_.size(); ++i) {
        // "--key=value" form
        String prefix = name + "=";
        if (args_[i].startsWith(prefix))
            return args_[i].substr(prefix.size());
        // "--key value" form
        if (args_[i] == name && i + 1 < args_.size())
            return args_[i + 1];
    }
    return def;
}

std::vector<String> CmdArguments::positional() const
{
    std::vector<String> pos;
    bool prevWasFlag = false;
    for (std::size_t i = 0; i < args_.size(); ++i) {
        if (args_[i].startsWith("-")) {
            prevWasFlag = true;
            // Skip value if next arg is not a flag
            if (args_[i].find("=") == String::npos &&
                i + 1 < args_.size() &&
                !args_[i + 1].startsWith("-"))
                ++i; // consume the value
        } else if (!prevWasFlag) {
            pos.push_back(args_[i]);
        } else {
            prevWasFlag = false;
        }
    }
    return pos;
}

} // namespace fw
