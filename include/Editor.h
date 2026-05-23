//
// Created by Ian on 2026/5/21.
//

#ifndef 文本编辑器_EDITOR_H
#define 文本编辑器_EDITOR_H
#include "MyStack.h"
#include <cassert>


struct Action{
	int type;//type=0为插入，1为删除
	char data;
	Action(){}
	Action(int t, char d):type(t), data(d){}
};
class Editor {
	private:
	char content[1024];
	int length;
	MyStack<Action> undoStack;
	MyStack<Action> redoStack;
	public:
	Editor();
	void undo();
	void redo();
	void handleInput(char c);
	void handleBackspace();
	void display();
};



#endif //文本编辑器_EDITOR_H
