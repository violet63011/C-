#include <iostream>
#include <string>

using namespace std;

// 统计一条英文句子中字母（a~z、A~Z）的个数，
// 空格、数字、标点都不计入。
int countLetters(const string& sentence) {
    int count = 0;

    for (string::size_type i = 0; i < sentence.size(); ++i) {
        char ch = sentence[i];

        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            ++count;
        }
    }

    return count;
}

int main() {
    string sentence;

    cout << "请输入一条英文句子：" << endl;
    getline(cin, sentence);  // 整行读入，保留其中的空格

    if (sentence.empty()) {
        cout << "句子为空。" << endl;
        return 1;
    }

    cout << "该句子中共有 " << countLetters(sentence) << " 个字母。" << endl;

    return 0;
}
