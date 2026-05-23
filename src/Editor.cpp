//
// Created by Ian on 2026/5/21.
//

#include "Editor.h"
#include "MyStack.h"
#include <conio.h>
#include <iostream>
#include <cstdlib>
using namespace std;

Editor::Editor() :length(0), current_batch_id(0), last_action_type(-1){
    content[0] = '\0';
}

void Editor::handleInput(char c) {
    assert(length<1024);

    if (last_action_type != 0) {
        current_batch_id++;
    }
    last_action_type = 0;

    content[length] = c;
    length++;

    Action input(0, c, current_batch_id);
    undoStack.push(input);
    redoStack.clear();

    if (c == ' ') {
        last_action_type = -1;
    }
}

void Editor::handleBackspace() {
    if(length <= 0) return;

    if (last_action_type != 1) {
        current_batch_id++;
    }
    last_action_type = 1;

    length--;
    char c = content[length];
    content[length] = '\0';

    Action back(1, c, current_batch_id);
    undoStack.push(back);
    redoStack.clear();
}

void Editor::undo() {
    if (undoStack.isEmpty()) {
        return;
    }

    int target_batch = undoStack.top_num().batch_id;

    while (!undoStack.isEmpty() && undoStack.top_num().batch_id == target_batch) {
        Action move = undoStack.top_num();
        undoStack.pop();

        if (move.type == 0) {
            length--;
            content[length] = '\0';
            Action undo_move(1, move.data, move.batch_id);
            redoStack.push(undo_move);
        }
        else {
            content[length] = move.data;
            length++;
            Action undo_move(0, move.data, move.batch_id);
            redoStack.push(undo_move);
        }
    }
    last_action_type = -1;
}

void Editor::redo() {
    if (redoStack.isEmpty()) {
        return;
    }

    int target_batch = redoStack.top_num().batch_id;

    while (!redoStack.isEmpty() && redoStack.top_num().batch_id == target_batch) {
        Action move = redoStack.top_num();
        redoStack.pop();

        if (move.type == 1) {
            content[length] = move.data;
            length++;
            Action redo_move(0, move.data, move.batch_id);
            undoStack.push(redo_move);
        }
        else {
            length--;
            content[length] = '\0';
            Action redo_move(1, move.data, move.batch_id);
            undoStack.push(redo_move);
        }
    }
    last_action_type = -1;
}

void Editor::display() {
    system("cls");
    for (int i=0;i<length;i++) {
        cout << content[i];
    }
    cout<<endl<<"----------------"<<endl<<"Current Timestamp: "<<time(0)<<endl;
    cout << "[Ctrl+Z: Undo] [Ctrl+Y: Redo] [Ctrl+T: Rollback 10s]" << endl;
}
void Editor::rollbackTo(time_t targetTime) {
    while (!undoStack.isEmpty() && undoStack.top_num().timestamp > targetTime) {
        undo();
    }
}