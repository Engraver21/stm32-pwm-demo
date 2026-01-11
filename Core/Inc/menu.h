#ifndef __MENU_H
#define __MENU_H

#include "main.h"
#include <stdio.h>

#define MENU_UP      1
#define MENU_DOWN    2
#define MENU_SELECT  3  
#define MENU_BACK    4

// 菜单项结构体
typedef struct MenuItem {
    char name[20];               // 菜单项名称
    void (*action)(void);        // 菜单项选择时执行的动作
    struct MenuItem* next;       // 指向下一个菜单项
    struct MenuItem* prev;       // 指向上一个菜单项
    struct MenuItem* submenu;    // 子菜单，若有
    struct MenuItem* parent;     // 父菜单
    uint8_t isSelected;          // 是否被选中
    uint8_t isActive;            // 是否可用
} MenuItem;

// 菜单结构体
typedef struct {
    MenuItem *items;            // 菜单项链表
    uint8_t item_count;         // 菜单项数量
    uint8_t current_index;      // 当前选中项索引
} Menu;

// 函数声明
void Menu_Init(Menu *menu, MenuItem *items, uint8_t item_count);  // 初始化菜单
void Menu_Display(Menu *menu);                                      // 显示当前菜单
void Menu_Update(Menu *menu, uint8_t key);                          // 更新菜单项
void menuAction1(void) ;
void menuAction2(void) ;
void menuAction3(void) ;
// 子菜单项的动作函数
void subMenuAction1(void) ;
void subMenuAction2(void) ;

#endif
