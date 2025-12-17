/** 
 * Filename：Menu.c
 * Author: MaiXiangBao
 * Function: A OLED-Based highly-extendable Menu System
 * @note current_selection的值为0 ~ n-1，Button模块被我删掉了，暂时没时间搞，直接在Timer里面判断好了
 */

#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Delay.h"
#include "AD.h"
#include "W25Q64.h"
#include "Serial.h"

/* ==============================================================================================
                                        枚举类型定义
   ============================================================================================== */

/**
 * @brief 选项模式枚举
 */
enum option_mode {
    PURE_TEXT,      // 0 - 纯文本模式
    SUBINTERFACE,   // 1 - 子界面模式
    EDITABLE,       // 2 - 可编辑模式
    INTERACTIBLE,   // 3 - 可交互模式
    NONE_MODE       // 4 - 无模式
};

/**
 * @brief 界面ID枚举
 */
enum interface_id {
    MENU_MAIN,      // 0 - 主菜单
    MENU_ADC,
    MENU_STORE,
    MENU_IMU,
	NONE_INTERFACE,
};

/**
 * @brief 数值模式枚举
 */
enum value_mode {
    FRACTION,       // 小数模式
    INTEGER,        // 整数模式
    NAN_MODE        // 非数值模式
};

/**
 * @brief 交互状态枚举
 */
enum interact_state {
    SELECT_MODE,    // 选择模式
    EDIT_MODE       // 编辑模式
};

/* ==============================================================================================
                                        结构体定义
   ============================================================================================== */

/**
 * @brief 界面结构体定义
 * @note 使用树状结构组织菜单关系，支持多级菜单和可编辑项
 */
typedef struct {
    short option_count;                 // 选项数量，范围1~4
    char option_text[4][20];           // 选项文本内容
    short option_mode[4];              // 选项模式：pure_text, subinterface, editable, interactible, none
    int option_value[4];               // 选项对应的数值
    short value_mode;                  // 数值模式：fraction, integer, nan
    int value_range[4];                // 数值范围限制
    short value_length;                // 数值显示长度
    short super_interface;             // 父级界面索引
    short subinterface[4];             // 子级界面索引
    short allow_edit;                  // 是否允许编辑模式：0禁止，1允许
    short allow_select;                // 是否允许选择
} Interface_TypeDef;

/* ==============================================================================================
                                        全局变量
   ============================================================================================== */

/**
 * @brief 界面配置数组
 * @note 预定义所有菜单界面的结构和内容
 */
Interface_TypeDef interface[100] = {
    [MENU_MAIN] = {    // 主菜单界面
        .option_count = 3,
        .option_text = {"ADC", "Store", "IMU", ""},
        .option_mode = {SUBINTERFACE, SUBINTERFACE, SUBINTERFACE, NONE_MODE},
        .option_value = {-1, -1, -1, -1},
        .value_range = {-1, -1, -1, -1},
        .value_mode = NAN_MODE,
        .value_length = -1,
        .super_interface = MENU_MAIN,
        .subinterface = {MENU_ADC, MENU_STORE, MENU_IMU, NONE_INTERFACE},
        .allow_edit = 0,
        .allow_select = 1,
    },
    [MENU_ADC] = {    // ADC界面
        .option_count = 3,
        .option_text = {"POT val:", "LDR val:", "NTC val:", ""},
        .option_mode = {PURE_TEXT, PURE_TEXT, PURE_TEXT, NONE_MODE},
        .option_value = {-1, -1, -1, -1},
        .value_range = {-1, -1, -1, -1},
        .value_mode = NAN_MODE,
        .value_length = -1,
        .super_interface = MENU_MAIN,
        .subinterface = {NONE_INTERFACE, NONE_INTERFACE, NONE_INTERFACE, NONE_INTERFACE},
        .allow_edit = 0,
        .allow_select = 0,
    },
    [MENU_STORE] = {    // STORE界面
        .option_count = 3,
        .option_text = {"POT val:", "LDR val:", "NTC val:", ""},
        .option_mode = {PURE_TEXT, PURE_TEXT, PURE_TEXT, NONE_MODE},
        .option_value = {-1, -1, -1, -1},
        .value_range = {-1, -1, -1, -1},
        .value_mode = NAN_MODE,
        .value_length = -1,
        .super_interface = MENU_MAIN,
        .subinterface = {NONE_INTERFACE, NONE_INTERFACE, NONE_INTERFACE, NONE_INTERFACE},
        .allow_edit = 0,
        .allow_select = 0,
    },
    [MENU_IMU] = {    // IMU界面
        .option_count = 3,
        .option_text = {"Roll:", "Pitch:", "Yaw:", ""},
        .option_mode = {PURE_TEXT, PURE_TEXT, PURE_TEXT, NONE_MODE},
        .option_value = {-1, -1, -1, -1},
        .value_range = {-1, -1, -1, -1},
        .value_mode = NAN_MODE,
        .value_length = -1,
        .super_interface = MENU_MAIN,
        .subinterface = {NONE_INTERFACE, NONE_INTERFACE, NONE_INTERFACE, NONE_INTERFACE},
        .allow_edit = 0,
        .allow_select = 0,
    },
};

// 系统状态变量
short current_state;        // 当前状态：SELECT_MODE 或 EDIT_MODE
short current_selection;    // 当前选中的选项索引（从1开始）
short current_interface;    // 当前界面ID
short temp_pos;             // 临时位置记录，用于返回时恢复选择位置

/* ==============================================================================================
                                        显示函数
   ============================================================================================== */

/**
 * @brief 初始化菜单系统
 */
void interface_init(void) {
    current_state = SELECT_MODE;
    current_selection = 0;
    current_interface = MENU_MAIN;
}

/**
 * @brief 显示当前界面
 * @note 根据界面配置显示标题、选项、数值和状态指示器
 */
void show_interface(void) {
    // 显示选择箭头
    for(int i = 0; i < interface[current_interface].option_count; i++){
        if(i == current_selection)
            OLED_ShowString(i + 1, 1, "> ");
        else
            OLED_ShowString(i + 1, 1, "  ");  
    }
    
    // 显示选项文本
    for (int i = 0; i < interface[current_interface].option_count; i++) {
        OLED_ShowString(i + 1, 3, interface[current_interface].option_text[i]);
    }
    
}

void Decode_Array(uint8_t* Array, uint16_t *Truer_Array, uint16_t Count){
    for(int i = 0; i < Count; i++){
        uint16_t high_byte = Array[i*2 + 1]; // 高字节
        uint16_t low_byte = Array[i*2];      // 低字节
        Truer_Array[i] = (high_byte << 8) | low_byte;
    }
}

uint8_t DataArray[6]; // 是这样的，ADC一个数字需要两个字节来存，就很傻逼
uint16_t Truer_DataArray[3];
void Refresh_Menu_Data(void){
    // 服了这个了
    if(current_interface == MENU_ADC){
        for(int i = 0;i < 3;i++)
            OLED_ShowNum(i + 1, 11, AD_GetValue(i), 4);
    }

    if(current_interface == MENU_STORE){
        W25Q64_ReadData(0x000000, DataArray, 6);
        Decode_Array(DataArray, Truer_DataArray, 3);
        for(int i = 0;i < 3;i++)
            OLED_ShowNum(i + 1, 11, Truer_DataArray[i], 4);
    }
	
}

void Menu_Update_Euler(void){
	if(current_interface == MENU_IMU){
		char yaw[5],pitch[5],roll[5];
		Get_Euler(yaw, pitch, roll);
		OLED_ShowString(1, 10, yaw);
		OLED_ShowString(2, 10, pitch);
		OLED_ShowString(3, 10, roll);
	}
}

void Encode_Array(uint16_t* Array, uint8_t *Truer_Array, uint16_t Count){
    for(int i = 0;i < Count;i++){
        Array[i] = (uint16_t)AD_GetValue(i);
        Truer_Array[i*2] = Array[i] & 0xFF; // 取低8位
        Truer_Array[i*2 + 1] = Array[i] >> 8; // 取高4位
    }
}

uint16_t SendArray[3];
uint8_t Truer_SendArray[6]; // 思路是这样的，12位分为低八位和高八位，俩俩一组
void Menu_SaveData(void){
    if(current_interface == MENU_ADC){
        W25Q64_SectorErase(0x000000);
        Encode_Array(SendArray, Truer_SendArray, 3);
        W25Q64_PageProgram(0x000000, Truer_SendArray, 6);
        OLED_ShowString(4, 1, "SAVED!");
    }
    if(current_interface == MENU_STORE){
        W25Q64_SectorErase(0x000000);
        OLED_ShowString(4, 1, "CLEARD!");
    }
}

void Menu_ShowConnected(void){
	OLED_ShowChar(4, 15, '+');
}

void Menu_ShowDisconnected(void){
	OLED_ShowChar(4, 15, '-');
}

/* ==============================================================================================
                                        操作函数
   ============================================================================================== */

/**
 * @brief 上移操作
 * @note 在选择模式下移动选择光标，在编辑模式下增加数值
 */
void up(void) {
    if(current_state == SELECT_MODE)
        current_selection = (current_selection + 1 + interface[current_interface].option_count) % interface[current_interface].option_count;    

    else if(current_state == EDIT_MODE){
        // 编辑模式：增加当前选项的数值
        int current_value = interface[current_interface].option_value[current_selection];
        int value_restriction = interface[current_interface].value_range[current_selection];
        
        interface[current_interface].option_value[current_selection] = (current_value + 1);
    
        // 数值范围检查和处理
        if (interface[current_interface].value_mode == FRACTION) {
            if (current_value >= value_restriction) {
                interface[current_interface].option_value[current_selection] = -value_restriction;
            }
        } else if (interface[current_interface].value_mode == INTEGER) {
            if (current_value >= value_restriction) {
                interface[current_interface].option_value[current_selection] = 0;
            }
        }
    }

    show_interface();
}

/**
 * @brief 下移操作
 * @note 在选择模式下移动选择光标，在编辑模式下减少数值
 */
void down(void) {
    if (current_state == SELECT_MODE)
        current_selection = (current_selection - 1 + interface[current_interface].option_count) % interface[current_interface].option_count;  

    else if(current_state == EDIT_MODE){
        // 编辑模式：减少当前选项的数值
        int current_value = interface[current_interface].option_value[current_selection];
        int value_restriction = interface[current_interface].value_range[current_selection];
        
        interface[current_interface].option_value[current_selection] = (current_value - 1);
        
        // 数值范围检查和处理
        if (interface[current_interface].value_mode == FRACTION) {
            if (current_value <= -value_restriction) {
                interface[current_interface].option_value[current_selection] = value_restriction;
            }
        } else if (interface[current_interface].value_mode == INTEGER) {
            if (current_value <= 0) {
                interface[current_interface].option_value[current_selection] = value_restriction;
            }
        }
    }

    show_interface();
}

/**
 * @brief 确认操作
 * @note 进入子菜单、切换编辑模式或执行交互功能
 */
void confirm(void) {
    short selection_mode = interface[current_interface].option_mode[current_selection];
    
    if (selection_mode == SUBINTERFACE) {
        // 进入子菜单
        current_interface = interface[current_interface].subinterface[current_selection];
        temp_pos = current_selection;  // 保存当前位置
        current_selection = 0;         // 重置为第一个选项
        OLED_Clear();
    } else if (selection_mode == EDITABLE) {
        // 切换编辑模式
        if (current_state == EDIT_MODE) {
            current_state = SELECT_MODE;
            OLED_ShowChar(1, 16, ' ');
        } else {
            current_state = EDIT_MODE;
            OLED_ShowChar(1, 16, 'E');
        }
    } else if (selection_mode == INTERACTIBLE) {
        // 执行交互功能（待扩展）
    }

    show_interface();
}

/**
 * @brief 返回操作
 * @note 退出编辑模式或返回上级菜单
 */
void backward(void) {
    if (current_state == EDIT_MODE) {
        // 退出编辑模式
        current_state = SELECT_MODE;
        OLED_ShowChar(1, 16, ' ');
    } else {
        // 返回上级菜单
        current_interface = interface[current_interface].super_interface;
        current_selection = temp_pos;  // 恢复之前的选择位置
        OLED_Clear();
    }

    show_interface();
}

/**
 * @brief 获取指定界面和选项的数值
 * @param INTERFACE 界面ID
 * @param selection 选项索引
 * @return 选项的数值
 */
int get_value(int INTERFACE, int selection) {
    return interface[INTERFACE].option_value[selection];
}
