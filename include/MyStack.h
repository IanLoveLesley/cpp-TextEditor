//
// Created by Ian on 2026/5/21.
// forked by corn on May 26, 2026
//

#ifndef 文本编辑器_MYSTACK_H
#define 文本编辑器_MYSTACK_H
const int MAX = 2048; // 由 100 增大到 2048， 避免 undo stack 过满造成异常
#include <cassert>

template<class T>
class MyStack{
	int top;
	T arr[MAX];
	public:
	MyStack(){
		top = -1;
	}
	// 从仅进行值的复制，改为传不可修改的常引用，在一定程度上降低内存开销
	bool push(const T& x){
		if(top >= MAX - 1){
			return false;
		}
		arr[++top] = x;
		return true;
	}
	bool pop(){
		if(top == -1){
			return false;
		}
		top--;
		return true;
	}
	T top_num(){
		assert(top != -1);
		return arr[top];
	}
	bool isEmpty(){
		return (top == -1);
	}
	int size(){
		return (top+1);
	}
	void clear(){
		top = -1;
		return;
	}
};



#endif //文本编辑器_MYSTACK_H
