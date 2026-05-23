//
// Created by Ian on 2026/5/21.
//

#ifndef 文本编辑器_EDITOR_H
#define 文本编辑器_EDITOR_H
#include "MyStack.h"
#include <cassert>
#include <ctime>

struct Action {
	int type;
	char data;
	int batch_id;
	time_t timestamp;

	Action() {}
	Action(int t, char d, int b) : type(t), data(d), batch_id(b) {
		timestamp = time(0);
	}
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
	void rollbackTo(time_t targetTime);
};

#endif //文本编辑器_EDITOR_H
