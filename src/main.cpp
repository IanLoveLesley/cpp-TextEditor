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
		c = _getch();

		switch (c) {
			case 8:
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

			default:
				if (c >= 32 && c <= 126) {
					editor.handleInput(c);
				}
				break;
		}

		//刷新屏幕
		editor.display();
	}

	return 0;
}