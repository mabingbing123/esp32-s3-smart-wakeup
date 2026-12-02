#include "ui_manager.h"

namespace {
bool s_ready = false;
}

bool ui_manager_init()
{
    // TODO: lv_init();
    // TODO: heap_caps_malloc(..., MALLOC_CAP_SPIRAM) 分配双显示缓冲
    // TODO: 注册 lv_disp_drv_t（flush_cb）与 lv_indev_drv_t（touchpad read_cb）
    // TODO: 全部成功后置 s_ready = true
    return false;
}

bool ui_manager_is_ready()
{
    return s_ready;
}
