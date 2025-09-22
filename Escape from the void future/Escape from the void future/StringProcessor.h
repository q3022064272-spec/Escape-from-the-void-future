#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
//————————————————————————————————————
//字符串处理器

class StringProcessor
{
public:
	//转换为小写，用于统一大小写
	std::string toLower(const std::string& str);
	//分隔字符串，用于判定
	std::vector<std::string> splitString(const std::string& str, char delimiter = ' ');
};