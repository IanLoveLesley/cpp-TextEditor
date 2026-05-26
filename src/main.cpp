//
// Created by Ian on 2026/5/21.
//
#include <iostream>
#include <conio.h>
#include "Editor.h"

using namespace std;

int main() {
	Editor editor;
	char c;

	editor.display();

	while (true) {
		c = _getch();// 只有输入字符时才刷新

		switch (c) {
			case 8: // backspace
				editor.handleBackspace();
				break;

			case 26: // Ctrl+Z
				editor.undo();
				break;

			case 25: // Ctrl+Y
				editor.redo();
				break;

			case 27: // ESC
				return 0;

			case 20: { // Ctrl + T
				time_t now = time(0);
				time_t tenSecondsAgo = now - 10; //回到十秒前
				editor.rollbackTo(tenSecondsAgo);
				editor.display();
				break;
			}

			default:
				if (c >= 32 && c <= 126) {
					editor.handleInput(c);
				}
				break;
		}

		editor.display();
	}

	return 0;
}