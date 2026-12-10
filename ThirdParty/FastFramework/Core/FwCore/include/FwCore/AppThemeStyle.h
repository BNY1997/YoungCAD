#pragma once

#include <FwCore/Export.h>
#include <FwCore/Color.h>
#include <FwCore/ColorGradient.h>
#include <FwCore/String.h>

namespace fw {

// Theme style settings for a component or the whole application.
struct FWCORE_EXPORT ThemeStyleSettings
{
    Color  primaryColor;
    Color  secondaryColor;
    Color  backgroundColor;
    Color  textColor;
    Color  borderColor;
    Color  accentColor;
    float  cornerRadius  = 4.0f;
    float  borderWidth   = 1.0f;
    String fontFamily;
    float  fontSize      = 12.0f;
};

// Application-level theme style manager.
class FWCORE_EXPORT AppThemeStyle
{
public:
    static AppThemeStyle& instance();

    const ThemeStyleSettings& settings() const noexcept;
    void setSettings(const ThemeStyleSettings& s);

    // Named style presets
    void applyLightTheme();
    void applyDarkTheme();

    // Per-property accessors
    Color  primaryColor()     const noexcept;
    Color  backgroundColor()  const noexcept;
    Color  textColor()        const noexcept;
    Color  accentColor()      const noexcept;
    String fontFamily()       const;
    float  fontSize()         const noexcept;

private:
    AppThemeStyle();
    ThemeStyleSettings settings_;
};

} // namespace fw
