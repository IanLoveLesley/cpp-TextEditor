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
    // assert(length<1024);
    // 避免程序在release版本中闪退，这里只需对新的输入不作响应即可
    if (length >= CONTENT_LENGTH - 1) return;

    // 如果前面为连续输入（不包括空格），那么该操作与前面操作处于同一批中
    // 否则不属于同一批，需要执行下面的 if 语句
    if (last_action_type != INSERT) { 
        current_batch_id++;
    }
    last_action_type = INSERT;

    content[length] = c;
    length++;

    // 这里把对象先生成好再push进去，可能会有一点性能损失。这是我们改进的目标。
    Action input(INSERT, c, current_batch_id);
    undoStack.push(input);
    redoStack.clear(); // 作为新的正常输入，触发 redoStack 的自动清空

    // 空格起到分割连续输入的作用，因此其在 last_action_type 中的值 SPLIT_BATCH = -1 与其他输入 INSERT = 0 不同
    // 注意，作为 push 进undoStack 的输入空格的操作， type 仍旧为 INSERT = 0
    if (c == ' ') {
        last_action_type = SPLIT_BATCH;
    }
}

void Editor::handleBackspace() {
    if(length <= 0) return; // 没有内容则无法空格删除

    // 如果前面为连续退格，那么该操作与前面操作处于同一批中
    // 否则不属于同一批
    if (last_action_type != ERASE) {
        current_batch_id++;
    }
    last_action_type = ERASE;

    length--;
    char c = content[length];
    content[length] = '\0';

    Action back(ERASE, c, current_batch_id);
    undoStack.push(back);
    redoStack.clear(); // 作为新的正常输入，触发 redoStack 的自动清空
}

void Editor::undo() {
    if (undoStack.isEmpty()) {
        return;
    }

    // 这是最严谨的获取目标批次的方法。
    // 因为在新的正常输入导致时间线变动时，依靠 current_batch_id 生成的批次数据可能并不连续
    int target_batch = undoStack.top_num().batch_id;

    // 在 undoStack 非空并且栈顶操作的批次与正在进行的批次相同，则继续进行操作
    while (!undoStack.isEmpty() && undoStack.top_num().batch_id == target_batch) {
        Action move = undoStack.top_num();
        undoStack.pop();

        // push 入 undoStack 的 Action::type 都是用户输入过程中执行的或者重做操作执行的操作 type
        // 因此执行的操作要反过来
        if (move.type == INSERT) {
            // 擦除操作
            length--;
            content[length] = '\0';
            Action undo_move(ERASE, move.data, move.batch_id);
            redoStack.push(undo_move);
        }
        else { // if (move.type == ERASE)
            content[length] = move.data;
            length++;
            Action undo_move(INSERT, move.data, move.batch_id);
            redoStack.push(undo_move);
        }
    }
    last_action_type = SPLIT_BATCH; // 仍旧分割批次，确保逻辑严谨性
}

void Editor::redo() {
    if (redoStack.isEmpty()) {
        return;
    }

    int target_batch = redoStack.top_num().batch_id;

    while (!redoStack.isEmpty() && redoStack.top_num().batch_id == target_batch) {
        Action move = redoStack.top_num();
        redoStack.pop();

        // push 入 redoStack 的 Action::type 都是撤销过程中执行的操作 type
        // 因此执行重做操作时，要反过来
        if (move.type == ERASE) {
            content[length] = move.data;
            length++;
            Action redo_move(INSERT, move.data, move.batch_id);
            undoStack.push(redo_move);
        }
        else { // if (move.type == INSERT)
            length--;
            content[length] = '\0';
            Action redo_move(ERASE, move.data, move.batch_id);
            undoStack.push(redo_move);
        }
    }
    last_action_type = SPLIT_BATCH;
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
    // 擦除所有时间戳大于目标时间戳的内容
    // 直接调用 undo() 函数，确保了 batch 系统的严谨性
    // 因此每一 batch 时间戳以其“最新”操作（在 undoStack 中排行更高的操作）的时间戳为准
    while (!undoStack.isEmpty() && undoStack.top_num().timestamp > targetTime) {
        undo();
    }
}