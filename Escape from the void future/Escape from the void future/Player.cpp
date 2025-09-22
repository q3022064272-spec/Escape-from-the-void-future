#include "Player.h"
//————————————————————————————————————
 //玩家类
	 Player::Player(std::string n) :name(n) {}
	 //获取玩家位置名称
	 std::string Player::getLocationName()
	 {
		 return playerLocation;
	 }

	 //位置移动
	 void Player::setLocation(std::string loc)
	 {
		 playerLocation = loc;
	 }
	 //添加道具
	 void Player::addItem(const std::string& str, Item* item)
	 {
		 inventory[str] = item;
	 }
	 //判断是否拥有道具
	 bool Player::hasPlayerItem(const std::string& itemName)//此处传入的是键!传值会报错
	 {
		 if (inventory.count(itemName) > 0)//计数itemName是否在inventory中出现过
		 {
			 return true;
		 }
		 else return false;
	 }
	 //获取玩家背包中指定的物品
	 Item* Player::getPlayerItem(const std::string& itemName)
	 {
		 auto ex = inventory.find(itemName);
		 if (ex != inventory.end())//如果找到该物品
		 {
			 return ex->second;//返回该物品的指针
		 }
		 else return nullptr;//如果没有则返回空指针
	 }

	 //打印背包内容
	 void Player::printPlayerItems() {//直接使用类的成员变量inventory

		 //先检查背包是否为空
		 if (inventory.empty())
		 {
			 std::cout << "背包是空的！" << std::endl;
			 return;
		 }
		 //遍历打印所有物品
		 std::cout << "你的背包里有：" << std::endl;
		 for (const auto& item : inventory)
		 {
			 std::cout << "-" << item.first << std::endl;
		 }
	 }