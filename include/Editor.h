//
// Created by Ian on 2026/5/21.
// forked by corn on May 26, 2026
//



#ifndef 文本编辑器_EDITOR_H
#define 文本编辑器_EDITOR_H
#include "MyStack.h"
#include <cassert>
#include <ctime>

// 改成了这种易于修改且含义清晰的写法
const int CONTENT_LENGTH = 1024;

// 原子操作的类型，其是相对于操作中的具体类型的
enum ActionType 
{
	SPLIT_BATCH = -1, // 分割不连续输入，使其进入不同的输入批次
	INSERT = 0,
	ERASE = 1
};

struct Action {
	int type;
	char data;
	// 将一系列操作作为整体捆成一批(a batch)，它们具有相同的 batch_id 值
	int batch_id;
	time_t timestamp;

	Action() {}
	Action(int t, char d, int b) : type(t), data(d), batch_id(b) {
		timestamp = time(0);
	}
};
class Editor {
private:
	char content[CONTENT_LENGTH];
	int length; // 文本区内容的长度
	MyStack<Action> undoStack;
	MyStack<Action> redoStack;

	int current_batch_id;
	int last_action_type;

public:
	Editor();
	void undo();
	void redo();
	void handleInput(char c);
	void handleBackspace();
	void display();
	void rollbackTo(time_t targetTime);
};

#endif //文本编辑器_EDITOR_H
