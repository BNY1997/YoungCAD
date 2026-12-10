#include <FwCore/AppThemeStyle.h>

namespace fw {

AppThemeStyle::AppThemeStyle()
{
    applyLightTheme();
}

AppThemeStyle& AppThemeStyle::instance()
{
    static AppThemeStyle inst;
    return inst;
}

const ThemeStyleSettings& AppThemeStyle::settings() const noexcept { return settings_; }
void AppThemeStyle::setSettings(const ThemeStyleSettings& s) { settings_ = s; }

void AppThemeStyle::applyLightTheme()
{
    settings_.primaryColor    = Color(0, 120, 215);
    settings_.secondaryColor  = Color(100, 100, 100);
    settings_.backgroundColor = Color(255, 255, 255);
    settings_.textColor       = Color(0, 0, 0);
    settings_.borderColor     = Color(200, 200, 200);
    settings_.accentColor     = Color(0, 90, 158);
    settings_.fontFamily      = "Segoe UI";
    settings_.fontSize        = 12.0f;
}

void AppThemeStyle::applyDarkTheme()
{
    settings_.primaryColor    = Color(0, 150, 255);
    settings_.secondaryColor  = Color(150, 150, 150);
    settings_.backgroundColor = Color(45, 45, 48);
    settings_.textColor       = Color(240, 240, 240);
    settings_.borderColor     = Color(70, 70, 75);
    settings_.accentColor     = Color(0, 180, 255);
    settings_.fontFamily      = "Segoe UI";
    settings_.fontSize        = 12.0f;
}

Color  AppThemeStyle::primaryColor()    const noexcept { return settings_.primaryColor; }
Color  AppThemeStyle::backgroundColor() const noexcept { return settings_.backgroundColor; }
Color  AppThemeStyle::textColor()       const noexcept { return settings_.textColor; }
Color  AppThemeStyle::accentColor()     const noexcept { return settings_.accentColor; }
String AppThemeStyle::fontFamily()      const          { return settings_.fontFamily; }
float  AppThemeStyle::fontSize()        const noexcept { return settings_.fontSize; }

} // namespace fw
