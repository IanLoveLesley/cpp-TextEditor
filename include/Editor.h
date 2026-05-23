//
// Created by Ian on 2026/5/21.
//

#ifndef 文本编辑器_EDITOR_H
#define 文本编辑器_EDITOR_H
#include "MyStack.h"
#include <cassert>

struct Action{
	int type; //type=0为插入，1为删除
	char data;
	int batch_id; // 批次号：用于合并连续操作

	Action(){}
	Action(int t, char d, int b):type(t), data(d), batch_id(b){}
};

class Editor {
private:
	char content[1024];
	int length;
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
};

#endif //文本编辑器_EDITOR_H
