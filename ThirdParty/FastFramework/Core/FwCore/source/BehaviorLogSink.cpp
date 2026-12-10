#include <FwCore/BehaviorCollector.h>
#include <FwCore/ConsoleEngine.h>
#include <chrono>
#include <cstdint>

namespace fw {

// BehaviorLogSink: writes completed behavior events to the log file via ConsoleEngine.
class BehaviorLogSink final : public IBehaviorSink
{
public:
    void onBehavior(const BehaviorEvent& e) noexcept override
    {
        try {
            const char* cat = "";
            switch (e.category()) {
                case BehaviorCategory::Command:  cat = "Command";  break;
                case BehaviorCategory::Function: cat = "Function"; break;
                case BehaviorCategory::Profile:  cat = "Profile";  break;
                case BehaviorCategory::Custom:   cat = "Custom";   break;
            }

            auto ns = e.duration().count();
            String attrs;
            for (const auto& kv : e.attributes()) {
                if (!attrs.empty()) attrs += " ";
                attrs += kv.first + ":" + kv.second;
            }

            String line = "[Behavior] id=" + String::fromInt(static_cast<int>(e.id())) +
                          " name=" + e.name() +
                          " category=" + String(cat) +
                          " duration_ns=" + String::fromInt(static_cast<int>(ns)) +
                          " depth=" + String::fromInt(static_cast<int>(e.depth()));
            if (!attrs.empty()) line += " attrs={" + attrs + "}";

            ConsoleEngine::instance().writeTextToLogFile(line);
        }
        catch (...) {
            // Sink must not propagate exceptions.
        }
    }
};

// Auto-register the log sink at startup.
namespace {
struct LogSinkRegistrar {
    LogSinkRegistrar() {
        BehaviorCollector::instance().registerSink(std::make_unique<BehaviorLogSink>());
    }
};
static LogSinkRegistrar s_logSinkRegistrar;
} // namespace

} // namespace fw
