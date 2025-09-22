#pragma once
#include <iostream>
#include <map>
#include "Item.h"
#include "StringProcessor.h"
//Item头文件
//字符串处理头文件
//————————————————————————————————————
//场景类
class Location
{
protected:
	StringProcessor* SP;
	std::string name;//场景名
	std::string description;//场景描述
	std::map<std::string, std::string>exits;//方向与目标位置
	std::map<std::string, Item*>items;//场景存在的道具
	bool isLocked = false;
public:
	Location(const std::string& n, const std::string& desc);

	//获取场景名
	std::string getLocName() const;//无需更改，加const

	//获取场景描述
	void PrintDesc() const;
	void addGoto(const std::string& dir, const std::string& loc);
	//检查指定方向是否可通行
	bool checkGoto(const std::string& dir) const;
	bool getIsLocked();
	void setIsLocked(bool b);
	//获取指定方向对应的区域
	std::string getDirTo(const std::string& dir);

	//可添加场景道具，支持初始化时更改
	void addItem(const std::string& str, Item* itemName);
	//移除场景道具，例如玩家拾取时
	void removeItem(const std::string& str);
	//查找该场景是否存在指定物品
	bool hasLocItem(const std::string& str) const;
	Item* getLocItem(const std::string& str)const;
	//打印场景中存在的所有物品
	void PrintLocationItems()const;
};

//子类：密室中央
class TheCenterOfSecretRoom :public Location
{
public:
	TheCenterOfSecretRoom(const std::string& n, const std::string& desc);
};
//子类：代码控制室
class CodeControlRoom :public Location
{
public:
	CodeControlRoom(const std::string& n, const std::string& desc);

};
//子类：逃生通道
class EscapePassage :public Location
{
public:
	EscapePassage(const std::string& n, const std::string& desc);
};