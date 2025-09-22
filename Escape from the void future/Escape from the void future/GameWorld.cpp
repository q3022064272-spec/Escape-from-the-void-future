#include "GameWorld.h"

// //————————————————————————————————————
// //游戏世界类

	 GameWorld::GameWorld() //构造,初始化世界
	 {
		 GameWorld::initializeWorld();
	 }
	 GameWorld::~GameWorld() //析构，删除世界
	 {
		 for (auto& pair : locations)
		 {
			 delete pair.second;
		 }
	 }
	 //初始化世界
	 void GameWorld::initializeWorld()
	 {	//初始化游戏状态
		 state = MENU;
		 //场景物品
		 //1.中央密室：u盘
		 centRoom.addItem("usbFlashDisk", &uDisk);
		 //2.代码控制室：纸条，钥匙
		 codeRoom.addItem("rustyKey", &rKey);
		 codeRoom.addItem("passwordNote", &note);
		 //3.逃生通道：无
		 
		 //初始化场景通向
		 //逃生通道←密室中央→代码控制室
		 centRoom.addGoto("left","逃生通道");
		 centRoom.addGoto("right", "代码控制室");
		 //密室中央←代码控制室
		 codeRoom.addGoto("left","密室中央");
		 //逃生通道→密室中央
		 escRoom.addGoto("right", "密室中央");

		 //初始化逃生通道上锁情况
		 escRoom.setIsLocked(true);

		 //初始化玩家位置
		 pl.setLocation(centRoom.getLocName());
	 }

	 //根据场景名获取位置指针
	 Location* GameWorld::getLocationPtr(const std::string& loc)
	 {
		 //查找名字对应的场景
		 if (loc == centRoom.getLocName())
		 {
			 return &centRoom;
		 }
		 else if (loc == codeRoom.getLocName())
		 {
			 return &codeRoom;
		 }
		 else if (loc == escRoom.getLocName())
		 {
			 return &escRoom;
		 }
		 else
		 {
			 std::cout << "输入场景名错误" << std::endl;
			 return 0;
		 }
	 }
	 //根据道具名获取道具指针
	 Item* GameWorld::getItemPtr(const std::string& it)
	 {
		 //查找名字对应的场景
		 if (it == rKey.getName())
		 {
			 return &rKey;
		 }
		 else if (it == uDisk.getName())
		 {
			 return &uDisk;
		 }
		 else if (it == note.getName())
		 {
			 return &note;
		 }
		 else
		 {
			 std::cout << "输入道具名错误" << std::endl;
			 return 0;
		 }

	 }
	 //根据谜题名获取谜题指针
	 Puzzle* GameWorld::getPuzzlePtr(const std::string& plz)
	 {
		 //查找名字对应的场景
		 if (plz == ironGate.getPuzzleName())
		 {
			 return &ironGate;
		 }
		 else if (plz == scrPuzzle.getPuzzleName())
		 {
			 return &scrPuzzle;
		 }
		 else
		 {
			 std::cout << "输入谜题名错误" << std::endl;
			 return 0;
		 }
	 }

	 //查看场景
	 void GameWorld::viewScene()
	 {
		 //调用Location.PrintDesc()，显示场景描述,注意指针方法调用符号->
		 getLocationPtr(pl.getLocationName())->PrintDesc();
		 //调用Location.PrintLocationItems()，显示场景物品
		 getLocationPtr(pl.getLocationName())->PrintLocationItems();
	 }

	 //玩家移动
	 void GameWorld::playerMove(std::string dir)//传入前往方向
	 {
		 //获取玩家所在的场景指针
		 Location* plloc = getLocationPtr(pl.getLocationName());
		 //调用Location.checkGoto，检查该场景的该方向是否可通行
		 if (plloc->checkGoto(dir))
		 {
			 //如果可通行
			 Location* dirto = getLocationPtr(plloc->getDirTo(dir));
			 //而且这个场景没有锁
			 if (dirto->getIsLocked() == false)
				//调用Player.setLocation，移动玩家到指定位置（参数为Location.getDirTo）
				pl.setLocation(plloc->getDirTo(dir));
			 //如果锁上则不可通行
			 else
				std::cout << "一扇上锁的大门挡住了你的去路！你踹了两脚，门纹丝不动。" << std::endl;

		 }
	 }

	 //拾取道具
	 //注意使用常量引用传递
	 void GameWorld::takeItem(const std::string& item)
	 {
		 //调用Location.hasItem，检查场景是否存在该道具
		 if (getLocationPtr(pl.getLocationName())->hasLocItem(item))
		 {
			 //调用player.addItem，往玩家背包添加该道具()
			 pl.addItem(item, getLocationPtr(pl.getLocationName())->getLocItem(item));
			 //调用Location.removeItem，从场景移除该道具
			 getLocationPtr(pl.getLocationName())->removeItem(item);
			 
			 std::cout << "你获得了：" << item << std::endl;
		 }
		 else std::cout << "场景中没有该物品" << std::endl;
	 }

	 //查看背包
	 void GameWorld::checkInventory()
	 {
		 //调用player.printPlayerItems，打印背包列表
		 pl.printPlayerItems();
	 }

	 //物品详情
	 void GameWorld::checkItem(const std::string& itemname)
	 {
		 //检查Player.hasItem，检查玩家是否持有该物品
		 if (pl.hasPlayerItem(itemname))
		 {
			 //如果有，则先获取该物品指针
			 Item* it = pl.getPlayerItem(itemname);
			 //然后调用Item.printDesc，显示该物品描述
			 it->printDesc();
		 }
	 }
	 //使用道具
	 void GameWorld::useItem(const std::string& itemname)
	 {
		 //判断是否拥有该道具
		 if (pl.hasPlayerItem(itemname))
		 {
			 std::cout << "你使用了: " << itemname << std::endl;
			 // 判断具体物品是否在正确位置使用，实现不同的效果
			 if ((itemname == "usbflashdisk") && (pl.getLocationName() == uDisk.getItemUseLocName()))
			 {
				 //计数3次
				 for (int i = 0; i < 4; i++)
				 {
					 //判断，超过三次失败
					 int count = i;
					 if (i <= 2)
					 {
						 std::cout << "你将U盘插入电脑，显示屏中出现了一行字："<< std::endl;
						 std::cout << "“请输入密码！”"<< std::endl;
							 std::cout << "尝试次数: " << count + 1 << " / 3" << std::endl;
						 scrPuzzle.Decryption();//调用铁门谜题解锁函数
						 //如果谜题已解决
						 if (scrPuzzle.getIsSolved())
						 {
							 //解锁逃生通道
							 escRoom.setIsLocked(false);
							 std::cout << "逃生通道已解锁！" << std::endl;
							 break;
						 }
						 else continue;
					 }
					 else
					 {
						 state = GameState::GAME_OVER;
						 std::cout << "你触发了警报，招来大量丧尸，你被埋没在尸群之中，游戏结束！ " << std::endl;
					 }
				 }
			 }
			 else if ((itemname == "rustykey") && (pl.getLocationName() == rKey.getItemUseLocName()))
			 {
				 //判断铁门是否已解锁
				 if (escRoom.getIsLocked() != false)
				 {
					 //调用铁门谜题解锁函数
					 ironGate.Decryption();
					 if (ironGate.getIsSolved())
					 {
						 //解锁逃生通道
						 escRoom.setIsLocked(false);
						 std::cout << "逃生通道已解锁！" << std::endl;
					 }
					 else std::cout << "解锁失败 " << std::endl;
				 }
				 else std::cout << "逃生通道未上锁，无需解锁" << std::endl;

			 }
			 else if(itemname == "passwordnote")
			 {
				 std::cout << "你使用了密码纸条" << std::endl;
				 std::cout << "上面写着：“1024”" << std::endl;
			 }
			 else
			 {
				 std::cout << "但没有可用的地方" << std::endl;
			 }
		 }
		 else std::cout << "你的背包里没有 '" << itemname << "'。" << std::endl;
	 
	 }
	 //help指令展示
	 void GameWorld::showHelp()
	 {
		 std::cout << "	可用命令:" << std::endl;
		 std::cout << "  start			- 开始游戏" << std::endl;
		 std::cout << "  go <方向>		- 向指定方向移动(right,left)" << std::endl;
		 std::cout << "  take <道具>		- 拾取道具" << std::endl;
		 std::cout << "  use <道具>		- 使用道具" << std::endl;
		 std::cout << "  look <道具>		- 查看物品描述" << std::endl;
		 std::cout << "  inventory		- 查看背包" << std::endl;
		 std::cout << "  escape		- 逃离密室" << std::endl;
		 std::cout << "  quit			- 退出游戏" << std::endl;
	 }
//————————————————————————————————————
//指令系统
		 //指令解析器，接收输入指令
		 void GameWorld::instructionParser(const std::string& str)
		 {
			 //调用splitString，将输入的参数str拆解为词语数组
			 //返回值为一个vector容器,Inst[0]为动词，Inst[1]为名词
			 std::vector<std::string> Inst = SP->splitString(str);

			 //这里会发生数组越界，待修复！
			 //原因：如果输入的字符串无法被分割成至少两个部分，那么访问Inst[1]就会数组越界

			 //修复：添加检查
			 if (Inst.empty()) 
			 {
				 std::cout << "预期输入：help"<< std::endl;
				 std::cout << "实际输入：" << Inst[0] << std::endl;
				 std::cout << "无效指令，输入“help”查看帮助" << std::endl;
				 return;
			 }
			 verb = Inst[0];//为了可读性，将Inst[0]赋给v，是动词

			 //这里需要判断Inst的大小是否大于0，如果是才访问，这样确保了安全性
			 noun = Inst.size() > 1 ? Inst[1] : "0";


			 //判断动词是否在动词指令数组中，如果在，调用动词处理器
			 if (std::find(vertArray.begin(), vertArray.end(), verb) != vertArray.end())
			 {
				 //无需参数，调用动词处理器commandverb
				 commandVerb();
			 }
			 else
			 {
				 std::cout << "预期输入：help" << std::endl;
				 std::cout << "实际输入：" << Inst[0] << std::endl;
				 std::cout << "无效指令，输入“help”查看帮助" << std::endl;
			 }
		 }
		 //动词处理器，判断动词指令类型
		 //调用该类型名词处理器
		 void GameWorld::commandVerb()
		 {	//判断游戏是否在运行中
			 if (state == GameState::PLAYING)
			 {	//运行中指令
				 if (verb == "go") commandGo();
				 else if (verb == "take") commandTake();
				 else if (verb == "use") commandUse();
				 else if (verb == "look")commandLook();
				 else if (verb == "inventory")commandInventory();
				 else if (verb == "help") commandHelp();
				 else if (verb == "escape")commandEscape();
				 else if (verb == "quit")commandQuit();
				 else std::cout << "该指令在当前状态下无效，请输入运行时指令" << std::endl;
			 }
			 //非运行中指令
			 else if (state == GameState::MENU || state == GameState::GAME_OVER)
			 {
				 if (verb == "start") commandStart();
				 else if (verb == "help") commandHelp();
				 else std::cout << "该指令在当前状态下无效，请输入非运行时指令" << std::endl;
			 }
			 
		 }
		 //名词处理器

		 //Go指令验证器
		 void GameWorld::commandGo()
		 {
			 //根据noun是否在方向指令数组中		//（标记：此处应改为使用find）
			 if (std::count(dirArray.begin(), dirArray.end(), noun) > 0)
			 {
				 //执行对应动词操作
				 //调用gameWorld中的方法playerMove，参数为传入的名词noun，即方向dir
				 playerMove(noun);
			 }
			 else std::cout << "指令无效！该方向不可通行" << std::endl;
		 }
		 //Take指令验证器
		 void GameWorld::commandTake()
		 {
			 //验证noun是否在item数组中
			 if (std::count(itemArray.begin(), itemArray.end(), noun) > 0)
			 {
				 //调用takeItem获取道具，参数为道具名
				 takeItem(noun);
				 //然后删除场景中item
			 }
			 else std::cout << "指令无效！不存在该物品" << std::endl;
		 }

		 //Use指令验证器
		 void GameWorld::commandUse()
		 {
			 //同上
			 if (std::count(itemArray.begin(), itemArray.end(), noun) > 0)
			 {
				 //判断物品，执行相应命令
				 useItem(noun);

			 }
			 else std::cout << "指令无效！不存在该物品" << std::endl;
		 }
		 void GameWorld::commandLook()
		 {
			 //同上
			 if (std::count(itemArray.begin(), itemArray.end(), noun) > 0)
			 {
				 //调用gameWorld中的方法checkItem
				 checkItem(noun);
			 }
			 else std::cout << "指令无效！不存在该物品" << std::endl;

		 }
		 void GameWorld::commandStart()
		 {
			 //已在上层判断游戏是否正在运行,这里无需再次判断
			 //游戏开始，将游戏状态改为PLAYING
			 state = GameState::PLAYING;
		 }
		 void GameWorld::commandInventory()
		 {
			 //调用gameWorld中的方法checkInventory，检查玩家背包
			 checkInventory();
		 }
		 void GameWorld::commandHelp()
		 {
			 //调用gameWorld中的方法showHelp()，查看帮助
			 showHelp();
		 }
		 void GameWorld::commandEscape()
		 {
			 //游戏胜利，将GameState退回到菜单
			 if (pl.getLocationName() == escRoom.getLocName())
			 {
				 std::cout << "成功逃出密室，获得虚空未来面试资格！" << std::endl;
				 state = GameState::MENU; 
			 }
			 else std::cout << "当前位置不在逃生通道" << std::endl;

		 }
		 void GameWorld::commandQuit()
		 {
			 //结束游戏，将GameState退回到菜单
			 std::cout << "已退出，返回菜单" << std::endl;
			 state = GameState::MENU;

		 }
	 //游戏主循环
		 //欢迎界面
	 void GameWorld::run() {
		 bool gameIsRunning = true;
		 std::string Input;

		 while (gameIsRunning) {
			 if (state == GameState::MENU)
			 {
				 std::cout << "===== ！逃离虚空未来！ =====  " << std::endl;
				 std::cout << "输入'start'开始游戏" << std::endl;
				 std::cout << "输入 'help' 查看可用命令" << std::endl;
				 //接收输入并处理
				 std::getline(std::cin, Input);
				 instructionParser(Input);
				 //处理输入
				 //输入quit时退出游戏
			 }
			 //游戏循环（当state == PLAYING）
			 else if (state == GameState::PLAYING)
			 {
				 //描述场景
				 viewScene();
				 //接收输入
				 std::getline(std::cin, Input);
				 instructionParser(Input);
				 //输入quit时退出游戏

			 }
			 else if (state == GameState::GAME_OVER)
			 {
				 std::cout << "已返回菜单" << std::endl;
				 state = GameState::MENU;

			 }
		 }
	 };