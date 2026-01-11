#include "menu.h"
#include "oled.h"
#include "key.h"


void Menu_Init(Menu *menu, MenuItem *items, uint8_t item_count) {
    // 检查传入的菜单项数组和数量
    if (items == NULL || item_count == 0) {
        printf("Error: Invalid items or item_count.\n");
        return;
    }

    // 初始化菜单项数组和菜单项数量
    menu->items = items;
    menu->item_count = item_count;

    // 设置当前选中的菜单项为第一个
    menu->current_index = 0;

    // 初始化菜单项的状态
    for (uint8_t i = 0; i < item_count; i++) {
        menu->items[i].isSelected = 0;  // 默认没有菜单项被选中
        menu->items[i].isActive = 1;    // 默认所有菜单项都是可用的
        menu->items[i].parent = NULL;   // 默认没有父菜单
        menu->items[i].submenu = NULL;  // 默认没有子菜单
    }

    // 设置第一个菜单项为选中状态
    if (menu->item_count > 0) {
        menu->items[menu->current_index].isSelected = 1;
    }
}
void Menu_Display(Menu *menu) {
    // 清屏
    OLED_Clear();

    // 假设 OLED 屏幕最多显示 4 行菜单项
    const uint8_t maxLines = 4;

    // 当前显示菜单项的起始位置
    uint8_t startLine = (menu->current_index >= maxLines) ? (menu->current_index - maxLines + 1) : 0;

    // 遍历并显示菜单项
    for (uint8_t i = 0; i < maxLines; i++) {
        uint8_t lineIndex = startLine + i;  // 当前行的菜单项索引

        // 如果当前行超过总菜单项数量，就停止
        if (lineIndex >= menu->item_count) {
            break;
        }

        // 获取当前菜单项
        MenuItem* currentItem = &menu->items[lineIndex];

        // 判断当前菜单项是否被选中
        if (menu->current_index == lineIndex) {
            // 高亮显示选中项，显示箭头
            OLED_ShowString(i+1, 1, "> ");  // 在选中的菜单项前加一个箭头
            OLED_ShowString(i+1, 3, currentItem->name);  // 显示菜单项名称
        } else {
            // 默认显示
            OLED_ShowString(i+1, 1, "  ");  // 默认没有箭头
            OLED_ShowString(i+1, 3, currentItem->name);  // 显示菜单项名称
        }

    }

    // 刷新 OLED 显示
    OLED_Display();
}
void Menu_Update(Menu *menu, uint8_t key) {
    // 检查按键并更新菜单项
    switch (key) {
        case MENU_UP:  // 上键，选择上一个菜单项
            if (menu->current_index > 0) {
                menu->current_index--;  // 向上移动
            }
            break;

        case MENU_DOWN:  // 下键，选择下一个菜单项
            if (menu->current_index < (menu->item_count - 1)) {
                menu->current_index++;  // 向下移动
            }
            break;

        case MENU_SELECT:  // 确认键，执行当前选中的菜单项的动作
            // 执行当前菜单项的动作
            if (menu->items[menu->current_index].action != NULL) {
                menu->items[menu->current_index].action();  // 调用当前菜单项的动作
            }

            // 如果当前菜单项有子菜单，进入子菜单
            if (menu->items[menu->current_index].submenu != NULL) {
                menu->current_index = 0;  // 重置当前子菜单的索引为0
                menu->items = menu->items[menu->current_index].submenu;  // 切换到子菜单
            }
            break;

        case MENU_BACK:  // 返回键，返回父菜单
            // 如果当前菜单项有父菜单，返回父菜单
            if (menu->items[menu->current_index].parent != NULL) {
                menu->current_index = 0;  // 重置为父菜单的第一个菜单项
                menu->items = menu->items[menu->current_index].parent->submenu;  // 切换到父菜单
            }
            break;

        default:
            break;
    }
}
MenuItem menuItems[] = {
        {"menu1", menuAction1, NULL, NULL, NULL, NULL, 0, 1},
        {"menu2", menuAction2, NULL, NULL, NULL, NULL, 0, 1},
        {"menu3", menuAction3, NULL, NULL, NULL, NULL, 0, 1},
    };
// 子菜单项数组
MenuItem subMenuItems[] = {
    {"submenu1", subMenuAction1, NULL, NULL, NULL, NULL, 0, 1},
    {"submenu2", subMenuAction2, NULL, NULL, NULL, NULL, 0, 1}
};

// 动作函数
void menuAction1(void) {
    // 执行菜单项1的动作
    printf("菜单项1被选中！\n");
}

void menuAction2(void) {
    // 执行菜单项2的动作
    printf("菜单项2被选中！\n");
}

void menuAction3(void) {
    // 执行菜单项3的动作
    printf("菜单项3被选中！\n");
}

// 子菜单项的动作函数
void subMenuAction1(void) {
    printf("子菜单项1被选中！\n");
}
// 子菜单项的动作函数
void subMenuAction2(void) {
    printf("子菜单项2被选中！\n");
}
/*操作的例子*/
 /*   Menu mainMenu;
    Menu_Init(&mainMenu, menuItems, 3);
    // 将子菜单与主菜单项关联 
    menuItems[0].submenu = subMenuItems;  // 主菜单项1拥有子菜单
    subMenuItems[0].parent = &menuItems[0];  // 子菜单项1的父菜单是主菜单项1
    subMenuItems[1].parent = &menuItems[0];  // 子菜单项2的父菜单是主菜单项1
    Menu_Display(&mainMenu);  // 初始化显示菜单
    while (1) {
        key = key_scan(0);
        if (key != 0) {
            Menu_Update(&mainMenu, key);
            Menu_Display(&mainMenu);
        }
    }*/