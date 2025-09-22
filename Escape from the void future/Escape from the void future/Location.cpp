#include "Location.h"
#include "Item.h"
#include "StringProcessor.h"
////————————————————————————————————————
////场景类

	Location::Location(const std::string& n, const std::string& desc) :
		name(n), description(desc) {
	}

	//获取场景名
	std::string Location::getLocName() const//无需更改，加const
	{
		return name;
	}
	//获取场景描述
	void Location::PrintDesc() const
	{
		std::cout << description << std::endl;
	}
	void Location::addGoto(const std::string& dir, const std::string& loc)
	{
		//向exits中添加地点
		exits[dir] = loc;
	}
	//检查指定方向是否可通行
	bool Location::checkGoto(const std::string& dir) const
	{
		auto loc = exits.find(dir);
		if (loc != exits.end())//如果找到该通道
		{
				return true;//返回可行
		}
		else
			return false;//如果没有则返回不可通行
	}
	bool Location::getIsLocked()
	{
		return isLocked;
	}
	void Location::setIsLocked(bool b)
	{
		isLocked = b;
	}

	//获取指定方向对应的区域
	std::string Location::getDirTo(const std::string& dir)
	{

		auto loc = exits.find(dir);
		if (loc != exits.end())//如果找到该区域
		{
			return loc->second;//返回该区域名称
		}
		else return "null";//如果没有则返回空
		//注意这里需要在使用时判断返回是否是空，如果是就不要移动
	}

	//可添加场景道具，支持初始化时更改
	void Location::addItem(const std::string& str, Item* itemName)
	{
		//向map items中添加道具
		items[SP->toLower(str)] = itemName;
	}
	//移除场景道具，例如玩家拾取时
	void Location::removeItem(const std::string& str)
	{
		//移除map items中道具,此处移除了Item的参数引用，因为移除只需要键
		items.erase(SP->toLower(str));
	}
	//查找该场景是否存在指定物品
	bool Location::hasLocItem(const std::string& str) const
	{
		//查找是否存在指定物品
		if (items.count(str) >= 0)
		{
			return true;
		}
		else return false;
	}
	Item* Location::getLocItem(const std::string& str)const
	{
		//获取该场景中的物品
		auto it = items.find(str);
		if (it != items.end())//如果找到该物品
		{
			return it->second;//返回该物品的指针
		}
		else return nullptr;//如果没有则返回空指针

	}
	//打印场景中存在的所有物品
	void Location::PrintLocationItems()const
	{
		//先检查场景是否为空
		if (items.empty())
		{
			std::cout << "当前场景中没有物品！" << std::endl;
			return;
		}
		//遍历打印所有物品
		std::cout << "你能看到该场景里有：" << std::endl;
		for (const auto& item : items)
		{
			std::cout << "-" << item.first << std::endl;
		}
	}

//子类：密室中央
TheCenterOfSecretRoom::TheCenterOfSecretRoom(const std::string& n, const std::string& desc) : Location(n, desc) {}

//子类：代码控制室
CodeControlRoom::CodeControlRoom(const std::string& n, const std::string& desc): Location(n,desc){}

//子类：逃生通道
EscapePassage::EscapePassage(const std::string& n, const std::string& desc) : Location(n, desc) {}
