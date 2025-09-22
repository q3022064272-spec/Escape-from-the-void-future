#pragma once
#include <iostream>
#include <string>

//————————————————————————————————————
//谜题类
class Puzzle
{
protected:
	std::string PuzzleName;//谜题名
	bool isSolved;
public:
	//构造函数传入名称,默认未解锁
	Puzzle(const std::string& n, const bool& b);
	//获取谜题名
	std::string getPuzzleName();
	//获取谜题解锁状态
	bool getIsSolved();
	//设置谜题解锁状态
	bool setIsSolved(bool b);
	//解谜
	virtual void Decryption();//虚函数，在子类中覆写

};
//谜题子类1：铁门谜题
class TheIronGatePuzzle :public Puzzle
{
public:
	TheIronGatePuzzle(const std::string& n, const bool& b);
	//override重写函数
	void Decryption()override;
};
//谜题子类2：显示屏谜题
class DisplayScreenPuzzle : public Puzzle
{
public:
	DisplayScreenPuzzle(const std::string& n, const bool& b);
	void Decryption()override;
};

