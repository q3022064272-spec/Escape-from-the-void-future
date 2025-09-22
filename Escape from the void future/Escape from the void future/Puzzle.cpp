#include "Puzzle.h"
#include <iostream>
//————————————————————————————————————
//谜题类
	Puzzle::Puzzle(const std::string& n, const bool& b) :PuzzleName(n), isSolved(b){}
	//获取谜题名
	std::string Puzzle::getPuzzleName()
	{
		return PuzzleName;
	}
	//获取谜题解锁状态
	bool Puzzle::getIsSolved()
	{
		return isSolved;
	}
	//设置谜题解锁状态
	bool Puzzle::setIsSolved(bool b)
	{
		isSolved = b;
		return isSolved;
	}
	//解谜
	void Puzzle::Decryption() {};//虚函数，在子类中覆写

//谜题子类1：铁门谜题

	TheIronGatePuzzle::TheIronGatePuzzle(const std::string& n, const bool& b) : Puzzle(n,b) {}
	//override重写函数
	void TheIronGatePuzzle::Decryption()
	{
			Puzzle::Decryption();
			setIsSolved(true);
			std::cout << "铁门已打开" << std::endl;
	}

//谜题子类2：显示屏谜题

	DisplayScreenPuzzle::DisplayScreenPuzzle(const std::string& n, const bool& b) : Puzzle(n, b) {}
	void DisplayScreenPuzzle::Decryption()
	{
		Puzzle::Decryption();
		if (isSolved == false)
		{
			//设置输入变量
			std::string inputPassword;
			std::cout << "请输入4位密码" << std::endl;
			//接收输入
			//原本使用的std::cin <<inputpassword报错
			//这里因为输入密码的地方用的是cin，cin只读取一个单词，不消耗换行符，然后输入的这个回车马上就被主循环读取到了
			//改为getline读取整行就好
			std::getline(std::cin, inputPassword);
			////vector存储用splitString分开的密码（这里待定，不确定有没有更合适的存储方法）
			
			//判断密码是否合规（是否等于4）
			if (inputPassword.size() != 4)
			{
				std::cout << "无效密码，必须为4位，请重试" << std::endl;
			}
			//判断密码是否正确
			else if (inputPassword == "1024")
			{
				setIsSolved(true);
				std::cout << "密码正确！" << std::endl;
			}
			else {
				std::cout << "密码错误，请重试！" << std::endl;
			}
		}
		else
		{
			std::cout << "谜题已经破解过了" << std::endl;
		}
	}
