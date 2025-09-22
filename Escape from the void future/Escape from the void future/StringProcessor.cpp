#include "StringProcessor.h"

//————————————————————————————————————
////字符串处理器
//转换为小写，用于统一大小写
std::string StringProcessor::toLower(const std::string& str) {
	std::string result = str;
	transform(result.begin(), result.end(), result.begin(), ::tolower);
	return result;
}

//分隔字符串，用于判定
//接收字符串与分隔符，分隔符默认为空格
std::vector<std::string> StringProcessor::splitString(const std::string& str, char delimiter) {
	std::vector<std::string> wordsArray;	//创建用于存储拆分后字符的数组
	std::string words;						//创建用于存储当前字符的字符串
	std::string lowerStr = toLower(str);	//调用toLower，将输入的str转换为小写
	for (char c : lowerStr) {					//遍历字符串，用于输入字符串中的每个字符
		//判断字符串是否为分隔符
		if (c == delimiter) {
			//如果是分隔符，检查一下token里有没有字词
			if (!words.empty()) {
				//如果有，将token作为一个词语添加到tokens中
				wordsArray.push_back(words);
				//然后清空token，避免空字符添加到结果中
				words.clear();
			}
		}
		//如果不是分隔符，将该字符添加到token中，组成词语
		else {
			words += c;
		}
	}
	if (!words.empty()) {//遍历结束后，检查words是否非空，将剩下的words装入数组
		wordsArray.push_back(words);
	}
	return wordsArray;//输出词语数组，动词为0，名词为1
}