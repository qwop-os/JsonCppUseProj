#include <iostream>
#include <fstream>
#include <string>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

// 安全获取数值的辅助函数（与之前相同）
long long get_safe_value(const json& j, long long default_val = 0) {
	if (j.is_number_integer() || j.is_number_float()) {
		return j.get<long long>();
	}
	return default_val;
}

// 递归遍历 JSON 对象，输出所有数值字段（千元 → 元）
// path: 当前字段的路径（例如 "balance_sheet.current_assets.cash"）
void traverse_json(const json& j, const string& path) {
	if (j.is_object()) {
		for (auto&[key, value] : j.items()) {
			// 跳过注释字段（可根据需要添加其他过滤条件）
			if (key == "_comment" || key == "_field_comments") {
				continue;
			}

			// 构建新路径
			string new_path = path.empty() ? key : path + "." + key;

			// 递归处理值
			traverse_json(value, new_path);
		}
	}
	else if (j.is_number()) {
		// 数值字段：从千元转换为元
		long long val_k = get_safe_value(j);
		long long val_yuan = val_k * 1000;
		cout << path << ": " << val_yuan << " 元" << endl;
	}
	else if (j.is_null()) {
		// 可以按需输出 null 或不输出
		 cout << path << ": null" << endl;
	}
	else if (j.is_array()) {
		for (size_t i = 0; i < j.size(); ++i) {
			string array_path = path + "[" + to_string(i) + "]";
			traverse_json(j[i], array_path);
		}
	}
	// 其他类型（字符串、布尔等）可忽略，或根据需求处理
}

int main() {
	// 可选：设置控制台编码
	// SetConsoleOutputCP(65001);

	ifstream file("BydBalanceSheet.json");
	if (!file.is_open()) {
		cerr << "错误：无法打开文件 BydBalanceSheet.json" << endl;
		return 1;
	}

	json data;
	try {
		file >> data;
	}
	catch (const json::parse_error& e) {
		cerr << "JSON 解析错误：" << e.what() << endl;
		return 1;
	}

	try {
		if (!data.contains("balance_sheet")) {
			cerr << "错误：JSON 中缺少 'balance_sheet' 节点" << endl;
			return 1;
		}

		// 从 balance_sheet 开始递归遍历
		traverse_json(data["balance_sheet"], "balance_sheet");
	}
	catch (const json::type_error& e) {
		cerr << "数据类型错误：" << e.what() << endl;
		return 1;
	}
	catch (const json::out_of_range& e) {
		cerr << "键不存在：" << e.what() << endl;
		return 1;
	}

	return 0;
}