#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include "display.h"

#include <esp_lcd_panel_io.h>
#include <esp_lcd_panel_ops.h>
#include <font_emoji.h>

#include <atomic>

// Theme color structure
struct ThemeColors {
    lv_color_t background;
    lv_color_t text;
    lv_color_t chat_background;
    lv_color_t user_bubble;
    lv_color_t assistant_bubble;
    lv_color_t system_bubble;
    lv_color_t system_text;
    lv_color_t border;
    lv_color_t low_battery;
};


class LcdDisplay : public Display {
protected:
    esp_lcd_panel_io_handle_t panel_io_ = nullptr;
    esp_lcd_panel_handle_t panel_ = nullptr;

    lv_draw_buf_t draw_buf_;
    lv_obj_t* status_bar_ = nullptr;
    lv_obj_t* content_ = nullptr;
    lv_obj_t* container_ = nullptr;
    lv_obj_t* side_bar_ = nullptr;
    lv_obj_t* preview_image_ = nullptr;

    // Watchface elements (created lazily)
    lv_obj_t* watch_container_ = nullptr;
    lv_obj_t* watch_time_row_ = nullptr;
    lv_obj_t* watch_time_label_ = nullptr;
    lv_obj_t* watch_seconds_label_ = nullptr;
    lv_obj_t* watch_date_label_ = nullptr;

    // Subpages (weather/alarm/stopwatch)
    lv_obj_t* watch_subpage_container_ = nullptr;
    lv_obj_t* weather_page_ = nullptr;
    lv_obj_t* alarm_page_ = nullptr;
    lv_obj_t* stopwatch_page_ = nullptr;
    // Subpage labels
    lv_obj_t* weather_label_ = nullptr;
    lv_obj_t* alarm_label_ = nullptr;
    lv_obj_t* stopwatch_label_ = nullptr;

    // Stopwatch state
    bool stopwatch_running_ = false;
    int  stopwatch_elapsed_ms_ = 0;
    lv_timer_t* stopwatch_timer_ = nullptr;

    // Alarm state (persisted via Settings)
    int alarm_hour_ = 7;
    int alarm_minute_ = 0;
    bool alarm_enabled_ = false;

    // Subpage enum/state
    enum WatchSubpage { SUBPAGE_MAIN = 0, SUBPAGE_WEATHER = 1, SUBPAGE_ALARM = 2, SUBPAGE_STOPWATCH = 3 };
    WatchSubpage current_subpage_ = SUBPAGE_MAIN;

    DisplayFonts fonts_;
    ThemeColors current_theme_;

    void SetupUI();
    virtual bool Lock(int timeout_ms = 0) override;
    virtual void Unlock() override;

protected:
    // 添加protected构造函数
    LcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel, DisplayFonts fonts, int width, int height);

public:
    ~LcdDisplay();
    virtual void SetEmotion(const char* emotion) override;
    virtual void SetIcon(const char* icon) override;
    virtual void SetPreviewImage(const lv_img_dsc_t* img_dsc) override;
#if CONFIG_USE_WECHAT_MESSAGE_STYLE
    virtual void SetChatMessage(const char* role, const char* content) override;
#endif

    // Add theme switching function
    virtual void SetTheme(const std::string& theme_name) override;

    // Watchface controls
    virtual void ShowWatchface(bool active) override;
    virtual void SetWatchTime(time_t now) override;

    // Watchface subpages
    void SetWatchSubpage(WatchSubpage page);
    void CycleWatchSubpage(int delta);
    int GetCurrentWatchSubpage() const { return static_cast<int>(current_subpage_); }

    // Interactions in Idle for volume buttons on subpages
    bool HandleVolumeUpClickInIdle();
    bool HandleVolumeDownClickInIdle();

    // Stopwatch helpers
    void StopwatchToggle();
    void StopwatchReset();
    void UpdateStopwatchLabel();

    // Alarm helpers
    void AlarmAdjustMinutes(int delta);
    void AlarmAdjustHours(int delta);
    void AlarmToggleEnabled();
    void UpdateAlarmLabel();

    // Weather helpers
    void SetWeatherText(const char* text);
    // LVGL timer callback (static member to access protected fields)
    static void StopwatchTimerCb(lv_timer_t* t);

};

// RGB LCD显示器
class RgbLcdDisplay : public LcdDisplay {
public:
    RgbLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                  int width, int height, int offset_x, int offset_y,
                  bool mirror_x, bool mirror_y, bool swap_xy,
                  DisplayFonts fonts);
};

// MIPI LCD显示器
class MipiLcdDisplay : public LcdDisplay {
public:
    MipiLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                   int width, int height, int offset_x, int offset_y,
                   bool mirror_x, bool mirror_y, bool swap_xy,
                   DisplayFonts fonts);
};

// // SPI LCD显示器
class SpiLcdDisplay : public LcdDisplay {
public:
    SpiLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                  int width, int height, int offset_x, int offset_y,
                  bool mirror_x, bool mirror_y, bool swap_xy,
                  DisplayFonts fonts);
};

// QSPI LCD显示器
class QspiLcdDisplay : public LcdDisplay {
public:
    QspiLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                   int width, int height, int offset_x, int offset_y,
                   bool mirror_x, bool mirror_y, bool swap_xy,
                   DisplayFonts fonts);
};

// MCU8080 LCD显示器
class Mcu8080LcdDisplay : public LcdDisplay {
public:
    Mcu8080LcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                      int width, int height, int offset_x, int offset_y,
                      bool mirror_x, bool mirror_y, bool swap_xy,
                      DisplayFonts fonts);
};
#endif // LCD_DISPLAY_H
