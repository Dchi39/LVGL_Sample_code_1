#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_home_save_btn(lv_event_t * e);
extern void action_home_next_btn(lv_event_t * e);
extern void action_screen1_next(lv_event_t * e);
extern void action_screen1_back(lv_event_t * e);
extern void action_screen2_next(lv_event_t * e);
extern void action_screen2_back(lv_event_t * e);
extern void action_screen3_back(lv_event_t * e);
extern void action_scn1_arc(lv_event_t * e);
extern void action_scr2_bar_val(lv_event_t * e);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/