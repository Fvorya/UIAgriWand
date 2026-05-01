SET(SOURCES ui_IdleScreen.c
    ui_MainMenu.c
    ui_Overview.c
    ui_History.c
    ui.c
    ui_comp_hook.c
    ui_helpers.c
    ui_events.c)

add_library(ui ${SOURCES})
