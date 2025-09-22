#pragma once
#include <iostream>
#include <map>
#include "Item.h"
//————————————————————————————————————
 //玩家类
class Player
{
protected:
	//名字
	std::string name;
	//当前位置
	std::string playerLocation;
	//map存储道具列表,存储编号对物品名
	std::map < std::string, Item*> inventory;
public:
	//构造函数，玩家名称和初始位置
	Player(std::string n);
	//获取玩家位置名称
	std::string getLocationName();

	//位置移动
	void setLocation(std::string loc);
	//添加道具
	void addItem(const std::string& str, Item* item);
	//判断是否拥有道具
	bool hasPlayerItem(const std::string& itemName);
	//获取玩家背包中指定的物品
	Item* getPlayerItem(const std::string& itemName);
	//打印背包内容
	void printPlayerItems();
};

