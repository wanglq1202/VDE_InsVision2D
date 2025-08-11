#pragma once
#include"blobdefine.h"
#include <iostream>
#include <cmath>
#include <ctime>
#include <vector>

using namespace std;







//双向链表，用于表示轮廓
struct Nodecontour {
	ccInsPointi data;
	Nodecontour* next;
	Nodecontour* prev;

	Nodecontour(ccInsPointi _data, Nodecontour* _next, Nodecontour* _prev) {
		data = _data;
		next = _next;
		prev = _prev;
	}

	Nodecontour(int _datax, int _datay, Nodecontour* _next, Nodecontour* _prev) {
		data = ccInsPointi(_datax, _datay);
		next = _next;
		prev = _prev;
	}


};

class ContoursLinkedList {
public:
	ContoursLinkedList() : head(nullptr), tail(nullptr) {}

	// 头部插入1[加判断]
	void insertFront__(ccInsPointi data) {
		Nodecontour* newNode = new Nodecontour(data, head, nullptr);


		if (head) {
			head->prev = newNode;
		}
		else {
			tail = newNode;
		}

		head = newNode;
		Size++;
	}


	// 头部插入2[加判断]
	void insertFront__(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, head, nullptr);

		if (head) {   //head
			head->prev = newNode;
		}
		else {
			tail = newNode;
		}

		head = newNode;
		Size++;
	}


	// 头部插入3[加判断]
	void insertFront__(ContoursLinkedList data1) {
		if (data1.head) {
			head->prev = data1.tail;
			head = data1.head;
		}
		Size += data1.Size;
	}



	// 头部插入1-1
	void insertFront(ccInsPointi data) {
		Nodecontour* newNode = new Nodecontour(data, head, nullptr);
		//
		head->prev = newNode;

		head = newNode;
		Size++;
	}


	// 头部插入2-1
	void insertFront(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, head, nullptr);
		//
		head->prev = newNode;
		head = newNode;
		Size++;
	}


	// 头部插入3-1
	void insertFront(ContoursLinkedList data1) {
		if (data1.head) {
			head->prev = data1.tail;
			head = data1.head;
		}
		Size += data1.Size;
	}






	// 尾部插入1[加判断]
	void insertBack__(ccInsPointi data) {
		Nodecontour* newNode = new Nodecontour(data, nullptr, tail);
		//
		if (Size > 0) {    //tail
			tail->next = newNode;
		}
		else {
			head = newNode;
		}
		Size++;
		tail = newNode;
	}


	// 尾部插入2[加判断]
	void insertBack__(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, nullptr, tail);


		if (Size > 0) {
			tail->next = newNode;
		}
		else {
			head = newNode;
		}
		Size++;
		tail = newNode;
	}


	// 尾部插入3[加判断]
	void insertBack__(ContoursLinkedList data1) {
		if (data1.head) {
			if (Size > 0) {
				tail->next = data1.head;
				tail = data1.tail;
			}
			else {
				head = data1.head;
				tail = data1.tail;

			}
		}
		Size += data1.Size;
	}


	// 尾部插入1-1
	void insertBack(ccInsPointi data) {
		Nodecontour* newNode = new Nodecontour(data, nullptr, tail);
		tail->next = newNode;
		Size++;
		tail = newNode;
	}


	// 尾部插入2-1
	void insertBack(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, nullptr, tail);

		tail->next = newNode;
		Size++;
		tail = newNode;
	}


	// 尾部插入3-1
	void insertBack(ContoursLinkedList data1) {
		if (data1.head) {
			tail->next = data1.head;
			tail = data1.tail;
		}
		Size += data1.Size;
	}


	//释放链表
	void releaseContoursLinkedList() {
		while (head) {
			Nodecontour* temp = head;
			head = head->next;
			delete temp;
		}
		head = nullptr;
		tail = nullptr;
		Size = 0;
	}





public:
	Nodecontour* head;
	Nodecontour* tail;
	int Size;
};




//单向链表，用于表示索引
struct NodeInt {
	int data;
	NodeInt* next;
	//NodeInt* prev;

	NodeInt(int _data, NodeInt* _next) {
		data = _data;
		next = _next;
	}
};

class IndexessLinkedList {
public:
	IndexessLinkedList() : head(nullptr), tail(nullptr) {}


	// 尾部插入1[加判断]
	void insertBack(int data) {
		//【实现1】
		NodeInt* newNode = new NodeInt(data, nullptr);

		if (Size > 0) {    //tail
			tail->next = newNode;
		}
		else {
			head = newNode;
		}
		Size++;
		tail = newNode;

	}


	// 尾部插入2[加判断]
	void insertBack(IndexessLinkedList data1) {
		if (data1.head) {
			if (tail) {
				tail->next = data1.head;
				tail = data1.tail;
			}
			else {
				head = data1.head;
				tail = data1.tail;

			}

		}
		Size += data1.Size;;
	}



	//删除等于指定值的元素
	//void erase_element(int element) {
	//	//[1]处理头节点
	//	if (head && head->data == element) {
	//		NodeInt* temp = head;
	//		head = head->next;
	//		delete temp;
	//		Size--;
	//	}
	//	if (Size==0) {
	//		return;
	//	}
	//	//[2]处理中间节点
	//	NodeInt* curr = head;
	//	while (curr && curr->next && curr->next->next) {
	//		if (curr->next->data == element) {
	//			NodeInt* temp = curr->next;
	//			curr->next = curr->next->next;
	//			curr->next->prev = curr;
	//			delete temp;
	//			Size--;
	//		}
	//		else {
	//			curr = curr->next;
	//		}
	//	}
	//	//[3]处理尾节点
	//	if (head!=tail && tail && tail->data == element) {
	//		NodeInt* previous_tail = tail->prev;
	//		if (previous_tail) previous_tail->next = nullptr;
	//		//delete tail;
	//		tail = previous_tail;
	//	}
	//}


	////删除等于指定值的元素
	//void erase_element(int element) {
	//	//[1]处理头节点
	//	if (head && head->data == element) {
	//		NodeInt* temp = head;
	//		head = head->next;
	//		delete temp;
	//		Size--;
	//	}
	//	//[2]处理中间节点
	//	NodeInt* curr = head;
	//	while (curr && curr->next && curr->next->next) {
	//		if (curr->next->data == element) {
	//			NodeInt* temp = curr->next;
	//			curr->next = curr->next->next;
	//			curr->next->prev = curr;
	//			delete temp;
	//			Size--;
	//		}
	//		else {
	//			curr = curr->next;
	//		}
	//	}
	//	//[3]处理尾节点
	//	if (head!=tail && tail && tail->data == element) {
	//		NodeInt* previous_tail = tail->prev;
	//		if(previous_tail)previous_tail->next = nullptr;
	//		//delete tail;
	//		tail = previous_tail;
	//	}
	//}


	//释放链表
	void releaseIndexessLinkedList() {
		while (head) {
			NodeInt* temp = head;
			head = head->next;
			delete temp;
		}
		head = nullptr;
		tail = nullptr;
		Size = 0;
	}


public:
	NodeInt* head;
	NodeInt* tail;
	int Size;
};






struct RunLength {
	ccInsPointi runStart;
	ccInsPointi runEnd;
	int start;
	int end;

	RunLength() {
		runStart.x = 0;
		runStart.y = 0;
		runEnd.x = 0;
		runEnd.y = 0;
		start = 0;
		end = 0;
	}


	RunLength(int start_, int end_, int rownum_) {
		runStart.x = start_;
		runStart.y = rownum_;
		runEnd.x = end_;
		runEnd.y = rownum_;
		//
		start = start_;
		end = end_;
	}
};






struct ContourNew {
	ContoursLinkedList ContourLeft;
	//std::vector<cv::Point> ContourLeft;
	//
	int type;        //true是外轮廓，false是外轮廓
	int IfActive;     //活跃程度：-1：已合并到其他轮廓中，0：已完成轮廓；1：还在生长中的轮廓


	//IndexessLinkedList  IndexBrother;
	//IndexessLinkedList  IndexSon;
	std::vector<int>  IndexBrother;
	std::vector<int>  IndexSon;


};





////vector
////vector
int find_contour(vector<ccInsPointi>& contour, ccInsPointi point);

int find_contour(vector<int>& contour_x, vector<int>& contour_y, ccInsPointi point);

int find_contour(vector<ccInsPointi>& contour, vector<int>& contour_x, ccInsPointi point);

int find_int(vector<int>& vt, int t);

void find_int2(vector<int>& vt, int t1, int&index1, int t2, int&index2);






void GetContoursByRuns_simple_label(ccInsImage& ImageThresh, vector <vector<vector<ccInsPointi>>>& contours);

void GetContoursByRuns_simple(ccInsImage& ImageThresh, std::vector <std::vector<ccInsPointi>>& contours, int label);