#pragma once
#include"pch.h"
#include <cmath>
#include<opencv2/opencv.hpp>
#include <ctime>
#include <opencv2\highgui\highgui.hpp>  
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
#include <forward_list>
#include <unordered_set>
//
#include "FunctionBase.h"
#include "InsDefineBase.h"






//【data:Point】双向链表，用于表示轮廓
struct Nodecontour {
	cv::Point data;
	Nodecontour* next;
	Nodecontour* prev;

	Nodecontour(cv::Point _data, Nodecontour* _next, Nodecontour* _prev) {
		data = _data;
		next = _next;
		prev = _prev;
	}

	Nodecontour(int _datax, int _datay, Nodecontour* _next, Nodecontour* _prev) {
		data = cv::Point(_datax, _datay);
		next = _next;
		prev = _prev;
	}


};

class ContoursLinkedList {
public:
	ContoursLinkedList() : head(nullptr), tail(nullptr) {}

	// 头部插入1[加判断]
	void insertFront__(cv::Point data) {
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
	void insertFront(cv::Point data) {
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
	void insertBack__(cv::Point data) {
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
	void insertBack(cv::Point data) {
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
	cv::Point runStart;
	cv::Point runEnd;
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


	//左轮廓尾点和右轮廓尾点
	//cv::Point LeftLastPoint;
	//cv::Point RightLastPoint;
	//vector<cv::Point> ContourRight;
	//int  IndexOri;        //初始索引号

	//void clear() {
	//	ContourLeft.clear();
	//	IndexBrother.clear();
	//	IndexSon.clear();
	//}

};










class Getcontours_runs {
public:
	//输出父子关系
	void GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& contlengths, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y);
	void GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& contlengths, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh);
public:
	////不输出父子关系
	//void GetContoursByRuns_Simple(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<int>& ConnectLabel);

};




int CountMinInt(vector<int> vec);
int CountMinInt(vector<int> vec, int& index);
int CountMaxInt(vector<int> vec);
int CountMaxInt(vector<int> vec, int& index);
template <typename T>
vector<int> sort_indexes_as(vector<T> &v);
template <typename T>
vector<size_t> sort_indexes_de(vector<T> &v);
int find_contour(vector<cv::Point>& contour, int x, int y);
int find_contour(vector<cv::Point>& contour, cv::Point point);
int find_int(vector<int>& vt, int t);
void find_int2(vector<int>& vt, int t1, int&index1, int t2, int&index2);
int find_contour_my(vector<cv::Point>& contour, cv::Point point);
int find_int_my(vector<int>& vt, int t);
void find_int2_my(vector<int>& vt, int t1, int&index1, int t2, int&index2);

