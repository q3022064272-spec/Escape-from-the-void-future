#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "Puzzle.h"
#include "Location.h"
#include "Item.h"
#include "StringProcessor.h"
#include "Player.h"
//游戏状态枚举
enum GameState : unsigned char {//使用unsigned char节省内存
	MENU,
	PLAYING,
	GAME_OVER,
	VICTORY
};
//————————————————————————————————————
 //游戏世界类
class GameWorld
{
public:
	//创建游戏状态实例
	GameState state;
	//此处注意创建顺序：先谜题，场景，后道具，玩家，因为有依赖关系
	//创建谜题实例
	TheIronGatePuzzle ironGate{ "铁门谜题" ,false };
	DisplayScreenPuzzle scrPuzzle{ "显示屏谜题" ,false };

	//创建场景实例
	TheCenterOfSecretRoom centRoom{ "密室中央", "场景描述：这是密室的中央，左边是逃生通道，右边是代码控制室" };
	CodeControlRoom codeRoom{ "代码控制室", "场景描述：这是一个代码控制室，有许多电脑，好像可以插入U盘" };
	EscapePassage escRoom{ "逃生通道", "场景描述：这是一个逃生通道，连接着外部世界" };

	//创建道具实例
	RustyKey rKey{ "生锈的钥匙","这是一个生锈的钥匙",centRoom.getLocName() ,ironGate.getPuzzleName() };
	UsbFlashDisk uDisk{ "U盘","这是一个U盘",codeRoom.getLocName(),scrPuzzle.getPuzzleName() };
	PasswordNote note{ "纸条","这是一个纸条",codeRoom.getLocName(),scrPuzzle.getPuzzleName() };


	//创建玩家实例
	Player pl{ "肉夹馍" };

	std::map<std::string, Location*>locations;//位置名与位置对应
	//创建字符串处理器指针
	StringProcessor* SP;


	GameWorld();
	~GameWorld();
	//初始化世界
	void initializeWorld();

	//————————————————————————————————————
	//游戏世界操作系统

	//根据场景名获取位置指针
	Location* getLocationPtr(const std::string& loc);
	//根据道具名获取道具指针
	Item* getItemPtr(const std::string& it);
	//根据谜题名获取谜题指针
	Puzzle* getPuzzlePtr(const std::string& plz);
	//查看场景
	void viewScene();
	//玩家移动
	void playerMove(std::string dir);
	//拾取道具
	//注意使用常量引用传递
	void takeItem(const std::string& item);
	//查看背包
	void checkInventory();
	//物品详情
	void checkItem(const std::string& itemname);
	//使用道具
	void useItem(const std::string& itemname);
	//help指令展示
	void showHelp();

	//————————————————————————————————————
	//指令处理系统
protected:
	//加入指令数组，用于在动词处理器中遍历比较
		//如果输入没反应说明忘记在这里加数组了
	std::vector<std::string> vertArray = { "go","take","use","look","start","help","inventory" ,"escape","quit" };
	//加入类型数组，用于在名词验证器中遍历比较
	std::vector<std::string> dirArray = { "left","right" };
	std::vector<std::string> itemArray = { "rustykey","usbflashdisk","passwordnote" };
	//加入字符串，用于接收分割后的动名词指令
	std::string verb;
	std::string noun;

public:
	//指令解析器，接收输入指令
	void instructionParser(const std::string& str);
	//动词处理器，判断动词指令类型
	//调用该类型名词处理器
	void commandVerb();
	//名词处理器：

	//Go指令验证器
	void commandGo();
	//Take指令验证器
	void commandTake();
	//Use指令验证器
	void commandUse();//以下以此类推
	void commandLook();
	void commandStart();
	void commandInventory();
	void commandHelp();
	void commandEscape();
	void commandQuit();
	//游戏主循环
	void run();

};

