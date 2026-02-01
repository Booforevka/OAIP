#pragma once
struct stack
{
	int data;
	stack* next;
};
void show(stack*& exam);
int pop(stack*& Example);
void push(int indata, stack*& Example);
void to_file(stack*& Mystack);
void from_file(stack*& Mystack);
void clear(stack*& Mystack);
void remove_multiples_of_3(stack*& Mystack);