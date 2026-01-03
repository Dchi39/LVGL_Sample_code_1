#include <lvgl.h>
#include <WiFi.h>
#include <SPI.h>
#include <Adafruit_NeoPixel.h>

#include "lovyanGfxSetup.h"
#include "ui/ui.h"
#include "ui/actions.h"
#include "ui/images.h"

/* =======================
   DEFINES & GLOBALS
   ======================= */

#define TFT_HOR_RES SCREEN_WIDTH
#define TFT_VER_RES SCREEN_HEIGHT
#define DRAW_BUF_SIZE (TFT_HOR_RES * TFT_VER_RES / 10 * (LV_COLOR_DEPTH / 8))

#define PIXEL_LED 6

LGFX tft;
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

Adafruit_NeoPixel strip(5, PIXEL_LED, NEO_GRB + NEO_KHZ800);


static char saved_name[64]; // Buffer to hold the saved name

/* =======================
   DISPLAY FLUSH
   ======================= */

void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    uint32_t w = lv_area_get_width(area);
    uint32_t h = lv_area_get_height(area);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.writePixels((lgfx::rgb565_t *)px_map, w * h);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

/* =======================
   TOUCH READ
   ======================= */

void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data)
{
    uint16_t x, y;
    bool touched = tft.getTouch(&x, &y);

    if (!touched)
    {
        data->state = LV_INDEV_STATE_RELEASED;
    }
    else
    {
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = x;
        data->point.y = y;
    }
}

//Keyboard event handler
void keyboard_event_handler(lv_event_t *e)
{
    const char *txt = lv_textarea_get_text(objects.screen0_txt_area);
    Serial.printf("Typed: %s\n", txt);
}

extern "C" void action_home_save_btn(lv_event_t * e){
    Serial.println("Save button pressed");

    /* 1. Read text from textarea */
    const char * txt =
        lv_textarea_get_text(objects.screen0_txt_area);

    /* 2. Store safely */
    strncpy(saved_name, txt, sizeof(saved_name) - 1);
    saved_name[sizeof(saved_name) - 1] = '\0';

    Serial.printf("Saved name: %s\n", saved_name);

    /* 3. Optional: show in message box */
    // lv_label_set_text(
    //     lv_msgbox_get_text(objects.scr3_msg),
    //     saved_name
    // );

    for (int i = 0; i < strip.numPixels(); i++)
    {
        strip.setPixelColor(i, strip.Color(100, 24, 100));
        strip.show();
        delay(40);
    }
}

extern "C" void action_home_next_btn(lv_event_t * e){
    Serial.println("Next button pressed");
    lv_scr_load(objects.screen1);
}

extern "C" void action_screen1_next(lv_event_t * e){
    Serial.println("Screen 1 Next button pressed");
    lv_scr_load(objects.screen2);
}

extern "C" void action_screen1_back(lv_event_t * e){
    Serial.println("Screen 1 Back button pressed");
    lv_scr_load(objects.main);
}
extern "C" void action_screen2_next(lv_event_t * e){
    Serial.println("Screen 2 Next button pressed");
    lv_scr_load(objects.screen3);

}
extern "C" void action_screen2_back(lv_event_t * e){
    Serial.println("Screen 2 Back button pressed");
    lv_scr_load(objects.screen1);
}
extern "C" void action_screen3_back(lv_event_t * e){
    Serial.println("Screen 3 Back button pressed");
    lv_scr_load(objects.screen2);
}

extern "C" void action_scn1_arc(lv_event_t * e)
{
    lv_obj_t *arc = (lv_obj_t *)lv_event_get_target(e);
    int value = lv_arc_get_value(arc);
    //set value to label names as screen1_arc_value
    lv_label_set_text_fmt(objects.screen1_arc_value, "%d", value);

    uint8_t r = 0, g = 0, b = 0;

    /* Brightness follows arc value */
    uint8_t brightness = map(value, 0, 100, 50, 255);
    strip.setBrightness(brightness);   // 👈 HERE

    /* Color zones */
    if (value <= 35)
    {
        g = map(value, 0, 35, 50, 255);
    }
    else if (value <= 70)
    {
        r = map(value, 36, 70, 50, 255);
    }
    else
    {
        b = map(value, 71, 100, 50, 255);
    }

    /* Apply to LEDs */
    for (int i = 0; i < strip.numPixels(); i++)
    {
        strip.setPixelColor(i, strip.Color(r, g, b));
    }

    strip.show();   // 👈 MUST be after setBrightness()
}

extern "C" void textarea_focused(lv_event_t * e)
{
    Serial.println("Textarea focused, showing keyboard");
    lv_obj_clear_flag(objects.screen0_keyboard, LV_OBJ_FLAG_HIDDEN);
}


extern "C" void action_scr2_bar_val(lv_event_t * e){
    lv_obj_t * bar = (lv_obj_t *)lv_event_get_target(e);
    int value = lv_bar_get_value(bar);

    uint8_t r = 0, g = 0, b = 0;

    /* Brightness follows bar value */
    uint8_t brightness = map(value, 0, 100, 50, 255);
    strip.setBrightness(brightness);   // 👈 HERE

    /* Color zones */
    if (value <= 35)
    {
        g = map(value, 0, 35, 50, 255);
    }
    else if (value <= 70)
    {
        r = map(value, 36, 70, 50, 255);
    }
    else
    {
        b = map(value, 71, 100, 50, 255);
    }
}

void setup()
{
    Serial.begin(115200);


    strip.begin();
    strip.clear();
    strip.show();

    tft.begin();
    tft.setRotation(0);
    tft.setBrightness(255);

    lv_init();
    lv_tick_set_cb((lv_tick_get_cb_t)millis);

    /* Display */
    lv_display_t *disp = lv_display_create(TFT_HOR_RES, TFT_VER_RES);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(
        disp,
        draw_buf,
        NULL,
        sizeof(draw_buf),
        LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* Touch */
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_touchpad_read);

    /* EEZ UI */
    create_screens();
    loadScreen(SCREEN_ID_MAIN);

    lv_keyboard_set_textarea(objects.screen0_keyboard, objects.screen0_txt_area);

    lv_obj_add_event_cb(objects.screen0_keyboard,
                    keyboard_event_handler,
                    LV_EVENT_VALUE_CHANGED,
                    NULL);


    lv_obj_add_event_cb(objects.screen0_txt_area,
                        textarea_focused,
                        LV_EVENT_FOCUSED,
                        NULL);

    /* Textarea settings */
    lv_textarea_set_cursor_click_pos(objects.screen0_txt_area, true);
    lv_textarea_set_one_line(objects.screen0_txt_area, false);

    Serial.println("Setup complete");
}

/* =======================
   LOOP
   ======================= */

void loop()
{
    lv_timer_handler();
    ui_tick();
    delay(5);
}
