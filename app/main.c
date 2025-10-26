#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include "lvgl.h"
#include "font_conf.h"
#include "page_conf.h"
#include "device_data.h"
#include "ble_mesh.h"
#include "utils.h"
#include "http_manager.h"
#include "audio_player_async.h"

//显示与输入设备注册 
extern void lv_port_disp_init(bool is_disp_orientation);
extern void lv_port_indev_init(void);
static uint32_t time_till_next = 1;

int main() {
    
    system_signal_init(); // 注册信号
    init_device_state(); // 初始化设备模型
    device_state_t *state = get_device_state();
    
    lv_init();  // lvgl内核
    lv_port_disp_init(state->is_disp_orientation);  // 显示
    lv_port_indev_init();   // 输入
    FONT_INIT();
    device_timer_init();
    init_async_audio_player();
#ifdef SIMULATOR_LINUX
    // Linux模拟器无ble mesh
    printf("Running in Linux simulator mode.\n");
#else
    printf("Running in T113 mode.111\n");
    wpa_manager_open();
    ble_mesh_init();
#endif

    http_request_create();  // http连接
    init_page_main();   // 切入主页面
    while (1) {
        time_till_next = lv_task_handler(); // 任务处理
        /**
         * 延时，保证cpu占有率不会过高
         */
        usleep(time_till_next*1000);
    }
    return 0;
}