#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *screen1;
    lv_obj_t *screen2;
    lv_obj_t *screen3;
    lv_obj_t *obj0;
    lv_obj_t *screen0_next_btn;
    lv_obj_t *obj1;
    lv_obj_t *screen0_txt_area;
    lv_obj_t *screen0_save_btn;
    lv_obj_t *screen0_keyboard;
    lv_obj_t *screen1_next_btn_1;
    lv_obj_t *screen1_back_btn_1;
    lv_obj_t *scr1_arc_value;
    lv_obj_t *obj2;
    lv_obj_t *screen1_arc_value;
    lv_obj_t *screen2_next_btn_1;
    lv_obj_t *screen2_back_btn_1;
    lv_obj_t *screen2_bar;
    lv_obj_t *obj3;
    lv_obj_t *scr_bar_val;
    lv_obj_t *screen3_back_btn_1;
    lv_obj_t *scr3_msg;
    lv_obj_t *scr3_dropdown;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_SCREEN1 = 2,
    SCREEN_ID_SCREEN2 = 3,
    SCREEN_ID_SCREEN3 = 4,
};

void create_screen_main();
void tick_screen_main();

void create_screen_screen1();
void tick_screen_screen1();

void create_screen_screen2();
void tick_screen_screen2();

void create_screen_screen3();
void tick_screen_screen3();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/