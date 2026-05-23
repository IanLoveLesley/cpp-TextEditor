//
// Created by Ian on 2026/5/21.
//

#include "Editor.h"
#include "MyStack.h"
#include <conio.h>
#include <iostream>
#include <cstdlib>
using namespace std;
Editor::Editor() :length(0){
    content[0] = '\0';
}
void Editor::handleInput(char c) {
    assert(length<1024);
    content[length] = c;
    length++;
    Action input(0,c);
    undoStack.push(input);
    redoStack.clear();
}
void Editor::handleBackspace() {
    assert(length>0);
    length--;
    char c = content[length];
    content[length] = '\0';
    Action back(1,c);
    undoStack.push(back);
    redoStack.clear();
}
void Editor::undo() {
    if (undoStack.isEmpty()) {
        return;
    }
    Action move = undoStack.top_num();
    undoStack.pop();
    if (move.type == 0) {
        length--;
        content[length] = '\0';
        Action undo_move(1,move.data);
        redoStack.push(undo_move);
    }
    else {
        content[length] = move.data;
        length++;
        Action undo_move(0,move.data);
        redoStack.push(undo_move);
    }
    return;
}
void Editor::redo() {
    if (redoStack.isEmpty()) {
        return;
    }
    Action move = redoStack.top_num();
    redoStack.pop();
    if (move.type == 1) {
        content[length] = move.data;
        length++;
        Action redo_move(0,move.data);
        undoStack.push(redo_move);
    }
    else {
        length--;
        content[length] = '\0';
        Action redo_move(1,move.data);
        undoStack.push(redo_move);
    }
    return;
}
void Editor::display() {
    system("cls");
    for (int i=0;i<length;i++) {
        cout << content[i];
    }
    return;
}