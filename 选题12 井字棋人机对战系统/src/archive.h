#pragma once
#include <string>
#include <vector>

// 存档只保存基本字段。读入时重放棋谱得到 end。
struct Match {
    int id = 0;
    char player = 'X';
    int level = 2; // 1 随机，2 搜索
    int tag = 0;   // 0 未标注，1 待复盘，2 已复盘，3 收藏
    std::string moves;
    char end = '.';
    std::string result() const;
};

struct LoadReport {
    bool missing = false;
    std::vector<int> badLines;
};

class Archive {
public:
    LoadReport load();
    const std::vector<Match>& list() const { return rows; }
    bool isReadOnly() const { return readOnly; }
    bool full() const { return nextId > 999999999; }

    // 保存成功时返回编号，失败时返回 0。写入失败也要撤销内存中的改动。
    int add(Match m);
    bool changeTag(int id, int tag);

private:
    std::vector<Match> rows;
    bool readOnly = false;
    int nextId = 1;
    const std::string path = "matches.csv";
    bool save() const;
};
