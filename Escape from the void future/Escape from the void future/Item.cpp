#include "Item.h"
////————————————————————————————————————
////道具类
	Item::Item(const std::string& n, const std::string& desc, std::string loc, std::string pzl) :
		name(n), description(desc), itemUseLocName(loc), itemPzlName(pzl) {
	}//构造函数初始化内存

	//获取道具名
	std::string Item::getName()
	{
		return name;
	}
	//打印道具描述
	void Item::printDesc()
	{
		std::cout << description << std::endl;
	}
	//获取场景可用场景名
	std::string Item::getItemUseLocName()
	{
		return itemUseLocName;
	}
	//获取道具对应谜题名
	std::string Item::getItemPzlName()
	{
		return itemPzlName;
	}

//道具子类1：生锈钥匙
	RustyKey::RustyKey(const std::string& n, const std::string& desc, std::string loc, std::string pzl) : Item(n, desc, loc, pzl) {}

//道具子类2：U盘
	UsbFlashDisk::UsbFlashDisk(const std::string& n, const std::string& desc, std::string loc, std::string pzl) : Item(n, desc, loc, pzl) {}

//道具子类3：密码纸条
	PasswordNote::PasswordNote(const std::string& n, const std::string& desc, std::string loc, std::string pzl) : Item(n, desc, loc, pzl) {}
