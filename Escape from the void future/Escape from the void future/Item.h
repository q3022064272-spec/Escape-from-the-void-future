#pragma once
#include <iostream>
//————————————————————————————————————
//道具类
class Item
{
protected:
	std::string name;//道具名
	std::string description;//道具描述
	std::string itemUseLocName;//道具可用场景名
	std::string itemPzlName;//道具对应谜题名
public:

	Item(const std::string& n, const std::string& desc, std::string loc, std::string pzl);

	//获取道具名
	std::string getName();
	//打印道具描述
	void printDesc();
	//获取场景可用场景名
	std::string getItemUseLocName();
	//获取道具对应谜题名
	std::string getItemPzlName();

};

//道具子类1：生锈钥匙
class RustyKey : public Item
{
public:
	RustyKey(const std::string& n, const std::string& desc, std::string loc, std::string pzl);
};

//道具子类2：U盘
class UsbFlashDisk : public Item
{
public:
	UsbFlashDisk(const std::string& n, const std::string& desc, std::string loc, std::string pzl);

};
//道具子类3：密码纸条
class PasswordNote : public Item
{
private:
	std::string passWord = "1024";
public:
	PasswordNote(const std::string& n, const std::string& desc, std::string loc, std::string pzl);
};

