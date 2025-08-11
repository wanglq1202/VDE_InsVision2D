#include "pch.h"
#include"Getcontours.h"
#include"BlobResultType.h"




//【1】从连通域中提取内外轮廓【传出vector<vector<vector<cv::Point>>>版本】
void  Getcontours::GetContoursByRegions(vector<Region>& connections, vector<vector<vector<cv::Point>>>& contours, int AreaMin, int offset_x, int offset_y) {
	contours.clear();
	//
	for (int i = 0; i < connections.size(); i++) {
		if (connections[i].area<AreaMin) {
			continue;
		}
		else {
			vector<vector<cv::Point>> contour;
			this->GetContourByRegion(connections[i], contour, offset_x, offset_y);
			//
			contours.push_back(contour);
		}
	}
	return;
}


void Getcontours::GetContourByRegion(Region& connections, vector<vector<cv::Point>>& contours, int offset_x, int offset_y) {
	//auto tm0 = insTime(0);

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourSimple> ActiveContours;
	vector<cv::Point> LeftPoints, RightPoints;
	//
	std::vector<int> activecontournow;
	std::vector<int> ActiveContourIndexes;
	//临时变量
	int runstarttemp = 0;
	cv::Point start_thisrun, end_thisrun;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;
	//
	int flag;


	/////////////【2.获取当前region的全部游程】
	std::vector<std::vector<RunLength>> runs(connections.col_informations.size());       //行数---该行的所有游程
	for (int i = 0; i < connections.col_informations.size(); i++) {
		for (int j = 0; j < connections.col_informations[i].size(); j += 2) {
			runs[i].push_back(RunLength(connections.col_informations[i][j], connections.col_informations[i][j + 1], connections.rowstart + i));
		}
	}

	//insInfo("GetContourByRegion1, %.3f ms", insTime2(&tm0));

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<RunLength> runs_lastrow = {};
	std::vector<RunLength> runs_thisrow = {};
	std::vector<RunLength> runs_nextrow = runs[0];
	int flagbreak = 0;
	//
	std::vector<int> index_intersectionwithlast;
	std::vector<int> index_intersectionwithnext;
	//
	std::vector<int> index_intersectionwithnext___now;
	std::vector<int> index_intersectionwithnext___last;

	//
	//【3.1】
	int start_now, end_now;
	int index_contour_left, index_contour_right;
	std::vector<ContourSimple>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	//
	for (int r = connections.rowstart; r <= connections.rowend; r++) {
		//【常用的临时变量抽取】
		int rownum_last = r - 1;
		int rownum_now = r;
		int rownum_next = r + 1;
		index_intersectionwithnext___last = index_intersectionwithnext___now;
		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
		//【1】提取
		//上一行
		runs_lastrow = runs_thisrow;
		auto runs_lastrow_begin = runs_lastrow.begin();
		//本行
		runs_thisrow = runs_nextrow;
		//下一行
		runs_nextrow.clear();
		if (r + 1 >= connections.rowstart && r + 1 <= connections.rowend) {
			runs_nextrow = runs[r - connections.rowstart + 1];
		}
		auto runs_nextrow_begin = runs_nextrow.begin();


		//【2】遍历本行所有游程
		for (int i = 0; i < runs_thisrow.size(); i++) {
			//【2-0】【常用的临时变量抽取】
			start_now = runs_thisrow[i].start;
			end_now = runs_thisrow[i].end;
			start_thisrun.x = start_now;
			start_thisrun.y = rownum_now;
			end_thisrun.x = end_now;
			end_thisrun.y = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (RunLength& element : runs_lastrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithlast.push_back(j);
				}
			}





			//[2]找出下一行与本行有交集的所有游程索引
			index_intersectionwithnext.clear();
			//[实现1]
			flagbreak = 0;
			j = -1;
			for (RunLength& element : runs_nextrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithnext.push_back(j);
					flagbreak = 1;
				}
			}
			if (flagbreak == 1) {
				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
			}
			else {
				index_intersectionwithnext___now[i * 2] = -1;
				index_intersectionwithnext___now[i * 2 + 1] = -1;
			}








			//[3]开始处理当前游程的轮廓关系

			//[3-1]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourSimple contournew;
				contournew.ContourLeft.Size = 0;
				contournew.ContourLeft.insertBack__(end_thisrun);
				contournew.ContourLeft.insertBack(start_thisrun);
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				if (ActiveContours.size() == 0) {
					contournew.IfMajor = 1;
				}
				else {
					contournew.IfMajor = 0;
				}
				//
				ActiveContourIndexes.push_back(ActiveContours.size());
				//
				LeftPoints.push_back(start_thisrun);    //尾
				RightPoints.push_back(end_thisrun);     //头
				//
				ActiveContours.push_back(contournew);
			}



			//[3-2]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourSimple contournew;
					contournew.ContourLeft.Size = 0;
					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					contournew.IfMajor = 0;
					//
					ActiveContourIndexes.push_back(ActiveContours.size());
					//
					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
					//
					ActiveContours.push_back(contournew);
				}
			}





			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					if (firstfather___start - start_now >= 2) {
						////判断firstfather___start - 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_thisrow.size();ind_n++) {
						//	if (runs_thisrow[ind_n].start<= firstfather___start - 1 && runs_thisrow[ind_n].end >= firstfather___start - 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else if (firstfather___start - start_now <= -2) {
						////判断firstfather___start + 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_lastrow.size(); ind_n++) {
						//	if (runs_lastrow[ind_n].start <= start_now-1 && runs_lastrow[ind_n].end >= start_now - 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now-1);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					//
					LeftPoints[valuetemp] = start_thisrun;
				}
			}



			//[3-4]交汇连通（当前游程与上一行有多个交集）
			if (index_intersectionwithlast.size() > 1) {
				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
				//当前数组下可能存在多组交汇连通
				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
					/*【子轮廓联结】*/
					//[1]计算父游程1和父游程2

					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);

					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);


					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						DoneCount++;
						//
						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
						if (valuetemp != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp);
							RightPoints.erase(RightPoints.begin() + valuetemp);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
						}
					}
					else {
						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
						//不互相指向
						//[0]
						left = ActiveContours.begin() + index_contour_left;
						right = ActiveContours.begin() + index_contour_right;
						//[1]处理轮廓点集
						left->ContourLeft.insertBack(right->ContourLeft);
						right->ContourLeft.head = nullptr;
						//[3]
						right->IfActive = -1;
						//
						left->IfMajor = (left->IfMajor || right->IfMajor);
						//
						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
						//
						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
						//
						if (valuetemp1 != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
							RightPoints.erase(RightPoints.begin() + valuetemp1);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);

						}

					}
				}

			}


			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					if (lastfather_end - end_now >= 2) {
						////判断lastfather_end - 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_lastrow.size(); ind_n++) {
						//	if (runs_lastrow[ind_n].start <= end_now + 1 && runs_lastrow[ind_n].end >= end_now + 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now-1);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else if (lastfather_end - end_now <= -2) {
						////判断lastfather_end + 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_thisrow.size(); ind_n++) {
						//	if (runs_thisrow[ind_n].start <= lastfather_end + 1 && runs_thisrow[ind_n].end >= lastfather_end + 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);

					}
					//
					RightPoints[valuetemp] = end_thisrun;
				}

			}




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/

				//[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];


				//[3]分析指向关系
				if (index_contour_left == index_contour_right) {
					//互相指向
					//【-------------------------------------------------外轮廓完结------------------------------------------------】
					left = ActiveContours.begin() + index_contour_left;
					left->IfActive = 0;
					left->type = 1;
					//
					DoneCount++;
					//
					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
					if (valuetemp != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp);
						RightPoints.erase(RightPoints.begin() + valuetemp);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
					}
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLeft.insertBack(right->ContourLeft);
					right->ContourLeft.head = nullptr;
					//[3]
					right->IfActive = -1;
					//
					left->IfMajor = (left->IfMajor || right->IfMajor);
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
					//index_contour_left从活动轮廓索引中去除
					if (valuetemp1 != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
						RightPoints.erase(RightPoints.begin() + valuetemp1);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
					}

				}

			}
		}

	}



	//insInfo("GetContourByRegion2, %.3f ms", insTime2(&tm0));



	cv::Point offset = cv::Point(offset_x, offset_y);
	/////////////【4.整理最终的轮廓结果】
	contours = vector<vector<cv::Point>>(DoneCount);
	//
	int b;
	int j;
	int indexson = 1;
	//
	for (ContourSimple&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive != 0) {
			element.ContourLeft.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		if (element.IfMajor == 1) {   //element.IfMajor==1
			//[4.1]当前轮廓作为连通域的外轮廓，放在contours[0]
			b = element.ContourLeft.Size;
			contours[0].resize(b);
			j = 0;
			while (element.ContourLeft.head) {
				contours[0][j] = element.ContourLeft.head->data + offset;
				//
				Nodecontour* temp = element.ContourLeft.head;
				element.ContourLeft.head = temp->next;
				element.ContourLeft.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
			if (contours[0].size() > 1 && contours[0].back() == contours[0].front()) {
				contours[0].pop_back();
			}
		}
		else {
			//[4.2]当前轮廓作为连通域的内轮廓
			b = element.ContourLeft.Size;
			contours[indexson].resize(b);
			j = 0;
			while (element.ContourLeft.head) {
				contours[indexson][j] = element.ContourLeft.head->data + offset;
				//
				Nodecontour* temp = element.ContourLeft.head;
				element.ContourLeft.head = temp->next;
				element.ContourLeft.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
			if (contours[indexson].size() > 1 && contours[indexson].back() == contours[indexson].front()) {
				contours[indexson].pop_back();
			}
			indexson++;
		}
		
	}


	//insInfo("GetContourByRegion3, %.3f ms", insTime2(&tm0));

	return;
}




//【2】从连通域中提取内外轮廓【传出自定义结构体版本】

void  Getcontours::GetContoursByRegions(vector<Region>& connections, vector<contoursofregion>& contoursresult, int AreaMin, int offset_x, int offset_y) {
	contoursresult.clear();
	//
	int indexregion = 0;
	for (int i = 0; i < connections.size(); i++) {
		if (connections[i].area >= AreaMin) {
			contoursofregion contourtemp;
			this->GetContourByRegion(connections[i], contourtemp, offset_x, offset_y);
			//
			contoursresult.push_back(contourtemp);
		}
	}
	return;
}





void  Getcontours::GetContoursByRegions(vector<Region>& connections, vector<contoursofregion>& contoursresult, int offset_x, int offset_y) {
	int count = connections.size();
	//
	contoursresult = vector<contoursofregion>(count);
	//
	int indexregion = 0;
	for (int i = 0; i < count; i++) {
		this->GetContourByRegion(connections[i], contoursresult[i], offset_x, offset_y);
	}
	return;
}


void  Getcontours::GetContourByRegion(Region& connections, contoursofregion&  contours, int offset_x, int offset_y) {
	//auto tm0 = insTime(0);

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourSimple> ActiveContours;
	vector<cv::Point> LeftPoints, RightPoints;
	//
	std::vector<int> activecontournow;
	std::vector<int> ActiveContourIndexes;
	//临时变量
	int runstarttemp = 0;
	cv::Point start_thisrun, end_thisrun;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;
	//
	int flag;


	/////////////【2.获取当前region的全部游程】
	int connectionscolsize = connections.col_informations.size();
	std::vector<std::vector<RunLength>> runs(connectionscolsize);       //行数---该行的所有游程
	for (int i = 0; i < connectionscolsize; i++) {
		int rowinform = connections.rowstart + i;
		for (int j = 0; j < connections.col_informations[i].size(); j += 2) {
			runs[i].push_back(RunLength(connections.col_informations[i][j], connections.col_informations[i][j + 1], rowinform));
		}
	}

	//insInfo("GetContourByRegion1, %.3f ms", insTime2(&tm0));

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<RunLength> runs_lastrow = {};
	std::vector<RunLength> runs_thisrow = {};
	std::vector<RunLength> runs_nextrow = runs[0];
	int flagbreak = 0;
	//
	std::vector<int> index_intersectionwithlast;
	std::vector<int> index_intersectionwithnext;
	//
	std::vector<int> index_intersectionwithnext___now;
	std::vector<int> index_intersectionwithnext___last;

	//
	//【3.1】
	int start_now, end_now;
	int index_contour_left, index_contour_right;
	std::vector<ContourSimple>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	//
	for (int r = connections.rowstart; r <= connections.rowend; r++) {
		//【常用的临时变量抽取】
		int rownum_last = r - 1;
		int rownum_now = r;
		int rownum_next = r + 1;
		index_intersectionwithnext___last = index_intersectionwithnext___now;
		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
		//【1】提取
		//上一行
		runs_lastrow = runs_thisrow;
		auto runs_lastrow_begin = runs_lastrow.begin();
		//本行
		runs_thisrow = runs_nextrow;
		//下一行
		runs_nextrow.clear();
		if (r + 1 >= connections.rowstart && r + 1 <= connections.rowend) {
			runs_nextrow = runs[r - connections.rowstart + 1];
		}
		auto runs_nextrow_begin = runs_nextrow.begin();


		//【2】遍历本行所有游程
		for (int i = 0; i < runs_thisrow.size(); i++) {
			//【2-0】【常用的临时变量抽取】
			start_now = runs_thisrow[i].start;
			end_now = runs_thisrow[i].end;
			start_thisrun.x = start_now;
			start_thisrun.y = rownum_now;
			end_thisrun.x = end_now;
			end_thisrun.y = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (RunLength& element : runs_lastrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithlast.push_back(j);
				}
			}





			//[2]找出下一行与本行有交集的所有游程索引
			index_intersectionwithnext.clear();
			//[实现1]
			flagbreak = 0;
			j = -1;
			for (RunLength& element : runs_nextrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithnext.push_back(j);
					flagbreak = 1;
				}
			}
			if (flagbreak == 1) {
				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
			}
			else {
				index_intersectionwithnext___now[i * 2] = -1;
				index_intersectionwithnext___now[i * 2 + 1] = -1;
			}








			//[3]开始处理当前游程的轮廓关系

			//[3-1]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourSimple contournew;
				contournew.ContourLeft.Size = 0;
				contournew.ContourLeft.insertBack__(end_thisrun);
				contournew.ContourLeft.insertBack(start_thisrun);
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				if (ActiveContours.size() == 0) {
					contournew.IfMajor = 1;
				}
				else {
					contournew.IfMajor = 0;
				}
				//
				ActiveContourIndexes.push_back(ActiveContours.size());
				//
				LeftPoints.push_back(start_thisrun);    //尾
				RightPoints.push_back(end_thisrun);     //头
				//
				ActiveContours.push_back(contournew);
			}



			//[3-2]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourSimple contournew;
					contournew.ContourLeft.Size = 0;
					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					contournew.IfMajor = 0;
					//
					ActiveContourIndexes.push_back(ActiveContours.size());
					//
					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
					//
					ActiveContours.push_back(contournew);
				}
			}





			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					if (firstfather___start - start_now >= 2) {
						////判断firstfather___start - 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_thisrow.size();ind_n++) {
						//	if (runs_thisrow[ind_n].start<= firstfather___start - 1 && runs_thisrow[ind_n].end >= firstfather___start - 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else if (firstfather___start - start_now <= -2) {
						////判断firstfather___start + 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_lastrow.size(); ind_n++) {
						//	if (runs_lastrow[ind_n].start <= start_now-1 && runs_lastrow[ind_n].end >= start_now - 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now-1);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					//
					LeftPoints[valuetemp] = start_thisrun;
				}
			}



			//[3-4]交汇连通（当前游程与上一行有多个交集）
			if (index_intersectionwithlast.size() > 1) {
				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
				//当前数组下可能存在多组交汇连通
				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
					/*【子轮廓联结】*/
					//[1]计算父游程1和父游程2

					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);

					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);


					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						DoneCount++;
						//
						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
						if (valuetemp != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp);
							RightPoints.erase(RightPoints.begin() + valuetemp);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
						}
					}
					else {
						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
						//不互相指向
						//[0]
						left = ActiveContours.begin() + index_contour_left;
						right = ActiveContours.begin() + index_contour_right;
						//[1]处理轮廓点集
						left->ContourLeft.insertBack(right->ContourLeft);
						right->ContourLeft.head = nullptr;
						//[3]
						right->IfActive = -1;
						//
						left->IfMajor = (left->IfMajor || right->IfMajor);
						//
						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
						//
						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
						//
						if (valuetemp1 != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
							RightPoints.erase(RightPoints.begin() + valuetemp1);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);

						}

					}
				}

			}


			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					if (lastfather_end - end_now >= 2) {
						////判断lastfather_end - 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_lastrow.size(); ind_n++) {
						//	if (runs_lastrow[ind_n].start <= end_now + 1 && runs_lastrow[ind_n].end >= end_now + 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now-1);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else if (lastfather_end - end_now <= -2) {
						////判断lastfather_end + 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_thisrow.size(); ind_n++) {
						//	if (runs_thisrow[ind_n].start <= lastfather_end + 1 && runs_thisrow[ind_n].end >= lastfather_end + 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);

					}
					//
					RightPoints[valuetemp] = end_thisrun;
				}

			}




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/

				//[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];


				//[3]分析指向关系
				if (index_contour_left == index_contour_right) {
					//互相指向
					//【-------------------------------------------------外轮廓完结------------------------------------------------】
					left = ActiveContours.begin() + index_contour_left;
					left->IfActive = 0;
					left->type = 1;
					//
					DoneCount++;
					//
					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
					if (valuetemp != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp);
						RightPoints.erase(RightPoints.begin() + valuetemp);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
					}
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLeft.insertBack(right->ContourLeft);
					right->ContourLeft.head = nullptr;
					//[3]
					right->IfActive = -1;
					//
					left->IfMajor = (left->IfMajor || right->IfMajor);
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
					//index_contour_left从活动轮廓索引中去除
					if (valuetemp1 != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
						RightPoints.erase(RightPoints.begin() + valuetemp1);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
					}

				}

			}
		}

	}


	//insInfo("GetContourByRegion2, %.3f ms", insTime2(&tm0));




	///////////【4.整理最终的轮廓结果】
	/*contour&  contouroutside, contour*& contoursinside, int& contoursinsidenum*/
	contours.contoursinsidenum = DoneCount - 1;
	contours.contourinside = new contour[DoneCount - 1];
	//
	int b;
	int j;
	int indexson = 0;
	//
	for (ContourSimple&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive != 0) {
			element.ContourLeft.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		if (element.IfMajor == 1) {   //element.IfMajor==1
			//[4.1]当前轮廓作为连通域的外轮廓，放在contours[0]
			b = element.ContourLeft.Size;
			contours.contouroutside.contourlength = b;
			contours.contouroutside.contour = new ccInsPoint[b];

			//contours.contouroutside.contourx = new double[b];
			//contours.contouroutside.contoury = new double[b];
			j = 0;
			while (element.ContourLeft.head) {
				contours.contouroutside.contour[j].X = element.ContourLeft.head->data.x + offset_x;
				contours.contouroutside.contour[j].Y = element.ContourLeft.head->data.y + offset_y;

				//contours.contouroutside.contourx[j] = element.ContourLeft.head->data.x + offset_x;
				//contours.contouroutside.contoury[j] = element.ContourLeft.head->data.y + offset_y;
				//
				Nodecontour* temp = element.ContourLeft.head;
				element.ContourLeft.head = temp->next;
				element.ContourLeft.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
		}
		else {
			//[4.2]当前轮廓作为连通域的内轮廓
			b = element.ContourLeft.Size;
			contours.contourinside[indexson].contourlength = b;
			contours.contourinside[indexson].contour = new ccInsPoint[b];

			//contours.contourinside[indexson].contourx = new double[b];
			//contours.contourinside[indexson].contoury = new double[b];
			j = 0;
			while (element.ContourLeft.head) {
				contours.contourinside[indexson].contour[j].X = element.ContourLeft.head->data.x + offset_x;
				contours.contourinside[indexson].contour[j].Y = element.ContourLeft.head->data.y + offset_y;

				//contours.contourinside[indexson].contourx[j] = element.ContourLeft.head->data.x + offset_x;
				//contours.contourinside[indexson].contoury[j] = element.ContourLeft.head->data.y + offset_y;
				//
				Nodecontour* temp = element.ContourLeft.head;
				element.ContourLeft.head = temp->next;
				element.ContourLeft.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
			indexson++;
		}

	}


	//insInfo("GetContourByRegion3, %.3f ms", insTime2(&tm0));

	return;
}










//测试版本：走方格子轮廓


void  Getcontours::GetContoursByRegions_Subpixel( vector<Region>& connections, vector<contoursofregion>& contoursresult, int offset_x, int offset_y) {
	int count = connections.size();
	//
	contoursresult = vector<contoursofregion>(count);
	//
	//parallel_for_(Range(0, count), [&](const Range& range) {
	//	for (int i = range.start; i < range.end; i++) {
	//		this->GetContourByRegion_Subpixel_new(connections[i], contoursresult[i], offset_x, offset_y);
	//	}
	//});

//#pragma omp parallel for 
	for (int i = 0; i < count; i++) {
		this->GetContourByRegion_Subpixel_new(connections[i], contoursresult[i], offset_x, offset_y);
	}
	return;
}



void  Getcontours::GetContourByRegion_Subpixel( Region& connections, contoursofregion&  contours, int offset_x, int offset_y) {
	//auto tm0 = insTime(0);

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourSimple> ActiveContours;
	vector<cv::Point> LeftPoints, RightPoints;
	//
	std::vector<int> activecontournow;
	std::vector<int> ActiveContourIndexes;
	//临时变量
	int runstarttemp = 0;
	cv::Point start_thisrun, end_thisrun;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;
	//
	int flag;


	/////////////【2.获取当前region的全部游程】
	int connectionscolsize = connections.col_informations.size();
	std::vector<std::vector<RunLength>> runs(connectionscolsize);       //行数---该行的所有游程
	for (int i = 0; i < connectionscolsize; i++) {
		int rowinform = connections.rowstart + i;
		for (int j = 0; j < connections.col_informations[i].size(); j += 2) {
			runs[i].push_back(RunLength(connections.col_informations[i][j], connections.col_informations[i][j + 1], rowinform));
		}
	}

	//insInfo("GetContourByRegion1, %.3f ms", insTime2(&tm0));

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<RunLength> runs_lastrow = {};
	std::vector<RunLength> runs_thisrow = {};
	std::vector<RunLength> runs_nextrow = runs[0];
	int flagbreak = 0;
	//
	std::vector<int> index_intersectionwithlast;
	std::vector<int> index_intersectionwithnext;
	//
	std::vector<int> index_intersectionwithnext___now;
	std::vector<int> index_intersectionwithnext___last;

	//
	//【3.1】
	int start_now, end_now;
	int index_contour_left, index_contour_right;
	std::vector<ContourSimple>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	//
	for (int r = connections.rowstart; r <= connections.rowend; r++) {
		//【常用的临时变量抽取】
		int rownum_last = r - 1;
		int rownum_now = r;
		int rownum_next = r + 1;
		index_intersectionwithnext___last = index_intersectionwithnext___now;
		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
		//【1】提取
		//上一行
		runs_lastrow = runs_thisrow;
		auto runs_lastrow_begin = runs_lastrow.begin();
		//本行
		runs_thisrow = runs_nextrow;
		//下一行
		runs_nextrow.clear();
		if (r + 1 >= connections.rowstart && r + 1 <= connections.rowend) {
			runs_nextrow = runs[r - connections.rowstart + 1];
		}
		auto runs_nextrow_begin = runs_nextrow.begin();


		//【2】遍历本行所有游程
		for (int i = 0; i < runs_thisrow.size(); i++) {
			//【2-0】【常用的临时变量抽取】
			start_now = runs_thisrow[i].start;
			end_now = runs_thisrow[i].end;
			start_thisrun.x = start_now;
			start_thisrun.y = rownum_now;
			end_thisrun.x = end_now;
			end_thisrun.y = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (RunLength& element : runs_lastrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithlast.push_back(j);
				}
			}





			//[2]找出下一行与本行有交集的所有游程索引
			index_intersectionwithnext.clear();
			//[实现1]
			flagbreak = 0;
			j = -1;
			for (RunLength& element : runs_nextrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithnext.push_back(j);
					flagbreak = 1;
				}
			}
			if (flagbreak == 1) {
				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
			}
			else {
				index_intersectionwithnext___now[i * 2] = -1;
				index_intersectionwithnext___now[i * 2 + 1] = -1;
			}








			//[3]开始处理当前游程的轮廓关系

			//[3-1]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
				//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				//[1]创建一对外轮廓
				ContourSimple contournew;
				contournew.ContourLeft.Size = 0;
				contournew.ContourLeft.insertBack__(end_thisrun);
				contournew.ContourLeft.insertBack(start_thisrun);
				//
				contournew.ContourLeftSubPixel.Size = 0;
				contournew.ContourLeftSubPixel.insertBack__(end_thisrun + cv::Point(1, 0));
				contournew.ContourLeftSubPixel.insertBack(start_thisrun);
				//
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				if (ActiveContours.size() == 0) {
					contournew.IfMajor = 1;
				}
				else {
					contournew.IfMajor = 0;
				}
				//
				ActiveContourIndexes.push_back(ActiveContours.size());
				//
				LeftPoints.push_back(start_thisrun);    //尾
				RightPoints.push_back(end_thisrun);     //头
				//
				ActiveContours.push_back(contournew);
			}



			//[3-2]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourSimple contournew;
					contournew.ContourLeft.Size = 0;
					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
					//
					contournew.ContourLeftSubPixel.Size = 0;
					contournew.ContourLeftSubPixel.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd + cv::Point(1, 1));
					contournew.ContourLeftSubPixel.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start, rownum_now + 2);



					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					contournew.IfMajor = 0;
					//
					ActiveContourIndexes.push_back(ActiveContours.size());
					//
					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
					//
					ActiveContours.push_back(contournew);
				}
			}





			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					if (firstfather___start - start_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
						//
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrun);

					}
					else if (firstfather___start - start_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
						//
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrun);

					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
						//
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrun);
					}
					//
					LeftPoints[valuetemp] = start_thisrun;
				}
			}



			//[3-4]交汇连通（当前游程与上一行有多个交集）
			if (index_intersectionwithlast.size() > 1) {
				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
				//当前数组下可能存在多组交汇连通
				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
					/*【子轮廓联结】*/
					//[1]计算父游程1和父游程2

					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);
					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start, rownum_now);



					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);
					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);




					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						DoneCount++;
						//
						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
						if (valuetemp != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp);
							RightPoints.erase(RightPoints.begin() + valuetemp);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
						}
					}
					else {
						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
						//不互相指向
						//[0]
						left = ActiveContours.begin() + index_contour_left;
						right = ActiveContours.begin() + index_contour_right;
						//[1]处理轮廓点集
						left->ContourLeft.insertBack(right->ContourLeft);
						right->ContourLeft.head = nullptr;
						//
						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
						right->ContourLeftSubPixel.head = nullptr;
						//[3]
						right->IfActive = -1;
						//
						left->IfMajor = (left->IfMajor || right->IfMajor);
						//
						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
						//
						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
						//
						if (valuetemp1 != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
							RightPoints.erase(RightPoints.begin() + valuetemp1);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);

						}

					}
				}

			}


			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					if (lastfather_end - end_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
						//
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrun + cv::Point(1, 0));

					}
					else if (lastfather_end - end_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
						//
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrun + cv::Point(1, 0));

					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
						//
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrun + cv::Point(1, 0));
					}
					//
					RightPoints[valuetemp] = end_thisrun;
				}
			}




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/

				//[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrun + cv::Point(0, 1));


				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];
				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrun + cv::Point(1, 1));


				//[3]分析指向关系
				if (index_contour_left == index_contour_right) {
					//互相指向
					//【-------------------------------------------------外轮廓完结------------------------------------------------】
					left = ActiveContours.begin() + index_contour_left;
					left->IfActive = 0;
					left->type = 1;
					//
					DoneCount++;
					//
					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
					if (valuetemp != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp);
						RightPoints.erase(RightPoints.begin() + valuetemp);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
					}
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLeft.insertBack(right->ContourLeft);
					right->ContourLeft.head = nullptr;
					//

					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
					right->ContourLeftSubPixel.head = nullptr;
					//[3]
					right->IfActive = -1;
					//
					left->IfMajor = (left->IfMajor || right->IfMajor);
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
					//index_contour_left从活动轮廓索引中去除
					if (valuetemp1 != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
						RightPoints.erase(RightPoints.begin() + valuetemp1);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
					}

				}

			}
		}

	}


	//insInfo("GetContourByRegion2, %.3f ms", insTime2(&tm0));




	///////////【4.整理最终的轮廓结果】
	/*contour&  contouroutside, contour*& contoursinside, int& contoursinsidenum*/
	contours.contoursinsidenum = DoneCount - 1;
	contours.contourinside = new contour[DoneCount - 1];
	//
	int b;
	int j;
	int indexson = 0;
	//
	for (ContourSimple&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive != 0) {
			element.ContourLeft.releaseContoursLinkedList();
			element.ContourLeftSubPixel.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		if (element.IfMajor == 1) {   //element.IfMajor==1
			//[4.1]当前轮廓作为连通域的外轮廓，放在contours[0]
			b = element.ContourLeftSubPixel.Size;
			contours.contouroutside.contourlength = b;
			contours.contouroutside.contour = new ccInsPoint[b];

			//contours.contouroutside.contourx = new double[b];
			//contours.contouroutside.contoury = new double[b];
			j = 0;
			while (element.ContourLeftSubPixel.head) {
				contours.contouroutside.contour[j].X = element.ContourLeftSubPixel.head->data.x + offset_x;
				contours.contouroutside.contour[j].Y = element.ContourLeftSubPixel.head->data.y + offset_y;

				//contours.contouroutside.contourx[j] = element.ContourLeftSubPixel.head->data.x + offset_x;
				//contours.contouroutside.contoury[j] = element.ContourLeftSubPixel.head->data.y + offset_y;
				//
				Nodecontour* temp = element.ContourLeftSubPixel.head;
				element.ContourLeftSubPixel.head = temp->next;
				element.ContourLeftSubPixel.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
		}
		else {
			//[4.2]当前轮廓作为连通域的内轮廓
			b = element.ContourLeftSubPixel.Size;
			contours.contourinside[indexson].contourlength = b;
			contours.contourinside[indexson].contour = new ccInsPoint[b];

			//contours.contourinside[indexson].contourx = new double[b];
			//contours.contourinside[indexson].contoury = new double[b];
			j = 0;
			while (element.ContourLeftSubPixel.head) {
				contours.contourinside[indexson].contour[j].X = element.ContourLeftSubPixel.head->data.x + offset_x;
				contours.contourinside[indexson].contour[j].Y = element.ContourLeftSubPixel.head->data.y + offset_y;

				//contours.contourinside[indexson].contourx[j] = element.ContourLeftSubPixel.head->data.x + offset_x;
				//contours.contourinside[indexson].contoury[j] = element.ContourLeftSubPixel.head->data.y + offset_y;
				//
				Nodecontour* temp = element.ContourLeftSubPixel.head;
				element.ContourLeftSubPixel.head = temp->next;
				element.ContourLeftSubPixel.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
			indexson++;
		}
		//
		element.ContourLeft.releaseContoursLinkedList();
	}


	//insInfo("GetContourByRegion3, %.3f ms", insTime2(&tm0));

	return;
}



//Leftpoints/rightpoints/indexes分别存储的稳定版本

//
//void  Getcontours::GetContourByRegion_Subpixel_new(Region& connections, contoursofregion& contours, int offset_x, int offset_y) {
//	//auto tm0 = insTime(0);
//
//	/////////////【1.预处理】
//	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
//	std::vector<ContourSimple_new> ActiveContours;
//	vector<cv::Point> LeftPoints, RightPoints;
//	//
//	std::vector<int> activecontournow;
//	std::vector<int> ActiveContourIndexes;
//	//临时变量
//	int runstarttemp = 0;
//	int  start_thisrunx, start_thisruny, end_thisrunx, end_thisruny;
//	int l_type, r_type;
//	vector<int>::iterator vt_iter;
//	int valuetemp, valuetemp1, valuetemp2;  //临时值
//	int firstfather___start, lastfather_end;
//	int start_now_sub1, end_now_add1;
//	//
//	int flag;
//
//
//	/////////////【2.获取当前region的全部游程】
//	int connectionscolsize = connections.col_informations.size();
//	std::vector<std::vector<Run>> runs(connectionscolsize);       //行数---该行的所有游程
//	for (int i = 0; i < connectionscolsize; i++) {
//		int rowinform = connections.rowstart + i;
//		for (int j = 0; j < connections.col_informations[i].size(); j += 2) {
//			runs[i].push_back(Run(connections.col_informations[i][j], connections.col_informations[i][j + 1], rowinform));
//		}
//	}
//
//	//insInfo("GetContourByRegion1, %.3f ms", insTime2(&tm0));
//
//	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
//	std::vector<Run> runs_lastrow = {};
//	std::vector<Run> runs_thisrow = {};
//	std::vector<Run> runs_nextrow = runs[0];
//	int flagbreak = 0;
//	//
//	std::vector<int> index_intersectionwithlast;
//	std::vector<int> index_intersectionwithnext;
//	//
//	std::vector<int> index_intersectionwithnext___now;
//	std::vector<int> index_intersectionwithnext___last;
//
//	//
//	//【3.1】
//	int start_now, end_now;
//	int index_contour_left, index_contour_right;
//	std::vector<ContourSimple_new>::iterator ActiveContours_temp, left, right;
//	int DoneCount = 0;
//	//
//	for (int r = connections.rowstart; r <= connections.rowend; r++) {
//		//【常用的临时变量抽取】
//		int rownum_last = r - 1;
//		int rownum_now = r;
//		int rownum_next = r + 1;
//		index_intersectionwithnext___last = index_intersectionwithnext___now;
//		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
//		//【1】提取
//		//上一行
//		runs_lastrow = runs_thisrow;
//		auto runs_lastrow_begin = runs_lastrow.begin();
//		//本行
//		runs_thisrow = runs_nextrow;
//		//下一行
//		runs_nextrow.clear();
//		if (r + 1 >= connections.rowstart && r + 1 <= connections.rowend) {
//			runs_nextrow = runs[r - connections.rowstart + 1];
//		}
//		auto runs_nextrow_begin = runs_nextrow.begin();
//
//
//		//【2】遍历本行所有游程
//		for (int i = 0; i < runs_thisrow.size(); i++) {
//			//【2-0】【常用的临时变量抽取】
//			start_now = runs_thisrow[i].start;
//			end_now = runs_thisrow[i].end;
//			start_thisrunx = start_now;
//			start_thisruny = rownum_now;
//			end_thisrunx = end_now;
//			end_thisruny = rownum_now;
//			//
//			start_now_sub1 = start_now - 1;
//			end_now_add1 = end_now + 1;
//
//
//			//【2-1】找出上一行游程中与当前游程有交集的部分
//			index_intersectionwithlast.clear();
//			//[实现1]
//			int j = -1;
//			for (Run& element : runs_lastrow) {
//				j++;
//				if (element.end < start_now_sub1) {
//					continue;
//				}
//				else if (end_now_add1 < element.start) {
//					break;
//				}
//				else {
//					index_intersectionwithlast.push_back(j);
//				}
//			}
//
//
//
//
//
//			//[2]找出下一行与本行有交集的所有游程索引
//			index_intersectionwithnext.clear();
//			//[实现1]
//			flagbreak = 0;
//			j = -1;
//			for (Run& element : runs_nextrow) {
//				j++;
//				if (element.end < start_now_sub1) {
//					continue;
//				}
//				else if (end_now_add1 < element.start) {
//					break;
//				}
//				else {
//					index_intersectionwithnext.push_back(j);
//					flagbreak = 1;
//				}
//			}
//			if (flagbreak == 1) {
//				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
//				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
//			}
//			else {
//				index_intersectionwithnext___now[i * 2] = -1;
//				index_intersectionwithnext___now[i * 2 + 1] = -1;
//			}
//
//
//
//
//
//
//
//
//			//[3]开始处理当前游程的轮廓关系
//
//			//[3-1]无父子轮廓(当前游程与上一行无交集)
//			if (index_intersectionwithlast.size() == 0) {
//				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
//					//【-------------------------------------------------创建外轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				 //[1]创建一对外轮廓
//				ContourSimple_new contournew;
//				//
//				contournew.ContourLeftheadx = end_thisrunx;
//				contournew.ContourLeftheady = end_thisruny;
//				contournew.ContourLefttailx = start_thisrunx;
//				contournew.ContourLefttaily = start_thisruny;
//
//				//contournew.ContourLeft.Size = 0;
//				//contournew.ContourLeft.insertBack__(end_thisrun);
//				//contournew.ContourLeft.insertBack(start_thisrun);
//				//
//				contournew.ContourLeftSubPixel.Size = 0;
//				contournew.ContourLeftSubPixel.insertBack__(end_thisrunx+1, end_thisruny);
//				contournew.ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//				//
//				contournew.IfActive = 1;
//				contournew.type = 1;
//				//
//				if (ActiveContours.size() == 0) {
//					contournew.IfMajor = 1;
//				}
//				else {
//					contournew.IfMajor = 0;
//				}
//				//
//				ActiveContourIndexes.push_back(ActiveContours.size());
//				//
//				LeftPoints.emplace_back(start_thisrunx, start_thisruny);    //尾
//				RightPoints.emplace_back(end_thisrunx, end_thisruny);     //头
//				//
//				ActiveContours.push_back(contournew);
//			}
//
//
//
//			//[3-2]分叉联通
//			if (index_intersectionwithnext.size() > 1) {
//				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
//				//【-------------------------------------------------创建内轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
//					ContourSimple_new contournew;
//					//
//					contournew.ContourLeftheadx = runs_nextrow[index_intersectionwithnext[j]].end;
//					contournew.ContourLeftheady = runs_nextrow[index_intersectionwithnext[j]].rownum;
//					contournew.ContourLefttailx = runs_nextrow[index_intersectionwithnext[j + 1]].start;
//					contournew.ContourLefttaily = runs_nextrow[index_intersectionwithnext[j + 1]].rownum;
//					//contournew.ContourLeft.Size = 0;
//					//contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
//					//contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
//					//contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
//					//contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
//					//
//					contournew.ContourLeftSubPixel.Size = 0;
//					contournew.ContourLeftSubPixel.insertBack__(runs_nextrow[index_intersectionwithnext[j]].end+1, runs_nextrow[index_intersectionwithnext[j]].rownum + 1);
//					contournew.ContourLeftSubPixel.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now + 1);
//					contournew.ContourLeftSubPixel.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start, rownum_now + 1);
//					contournew.ContourLeftSubPixel.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start, rownum_now + 2);
//
//
//
//					//
//					contournew.IfActive = 1;
//					contournew.type = 0;               //定义为内轮廓
//					contournew.IfMajor = 0;
//					//
//					ActiveContourIndexes.push_back(ActiveContours.size());
//					//
//					LeftPoints.emplace_back(contournew.ContourLefttailx, contournew.ContourLefttaily);    //尾
//					RightPoints.emplace_back(contournew.ContourLeftheadx, contournew.ContourLeftheady);  //头
//					//
//					ActiveContours.push_back(contournew);
//				}
//			}
//
//
//
//
//
//			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast[0];
//				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
//					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].start, runs_lastrow[valuetemp2].rownum);
//					int valuetemp_1 = ActiveContourIndexes[valuetemp];
//					firstfather___start = runs_lastrow[valuetemp2].start;
//					//
//					if (firstfather___start - start_now >= 1) {
//						ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
//						ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
//
//						//ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
//						//ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//						//
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//
//					}
//					else if (firstfather___start - start_now <= -1) {
//						ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
//						ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
//
//						//ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now - 1);
//						//ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//						//
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
//						ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
//
//						//ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//						//
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//					}
//					//
//					LeftPoints[valuetemp] = cv::Point(start_thisrunx, start_thisruny);
//					//LeftPoints[valuetemp].x = start_thisrunx;
//					//LeftPoints[valuetemp].y = start_thisruny;
//				}
//			}
//
//
//
//			//[3-4]交汇连通（当前游程与上一行有多个交集）
//			if (index_intersectionwithlast.size() > 1) {
//				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
//				//当前数组下可能存在多组交汇连通
//				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
//					/*【子轮廓联结】*/
//					//[1]计算父游程1和父游程2
//
//					//[2]找到当前交汇连通对应的左轮廓和右轮廓
//					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].start, runs_lastrow[index_intersectionwithlast[a + 1]].rownum)];
//					//
//					ActiveContours[index_contour_left].ContourLefttailx = runs_lastrow[index_intersectionwithlast[a + 1]].start - 1;
//					ActiveContours[index_contour_left].ContourLefttaily = rownum_now;
//					//
//					//ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);
//					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start, rownum_now);
//
//
//
//					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].end, runs_lastrow[index_intersectionwithlast[a]].rownum)];
//					//
//					ActiveContours[index_contour_left].ContourLeftheadx = runs_lastrow[index_intersectionwithlast[a]].end + 1;
//					ActiveContours[index_contour_left].ContourLeftheady = rownum_now;
//
//					//ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);
//					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);
//
//
//
//
//					//[3]分析指向关系
//					if (index_contour_left == index_contour_right) {
//						//互相指向
//						//【------------------------------------------------内轮廓完结------------------------------------------------】
//						left = ActiveContours.begin() + index_contour_left;
//						left->IfActive = 0;
//						left->type = 0;
//						//
//						DoneCount++;
//						//
//						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
//						if (valuetemp != -1) {
//							LeftPoints.erase(LeftPoints.begin() + valuetemp);
//							RightPoints.erase(RightPoints.begin() + valuetemp);
//							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
//
//							//auto iLeftPoints = LeftPoints.begin();
//							//std::advance(iLeftPoints, valuetemp);
//							//LeftPoints.erase(iLeftPoints);
//							//auto iRightPoints = RightPoints.begin();
//							//std::advance(iRightPoints, valuetemp);
//							//RightPoints.erase(iRightPoints);
//							//auto iActiveContourIndexes = ActiveContourIndexes.begin();
//							//std::advance(iActiveContourIndexes, valuetemp);
//							//ActiveContourIndexes.erase(iActiveContourIndexes);
//						}
//					}
//					else {
//						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//						//不互相指向
//						//[0]
//						left = ActiveContours.begin() + index_contour_left;
//						right = ActiveContours.begin() + index_contour_right;
//						//[1]处理轮廓点集
//						left->ContourLefttailx = right->ContourLefttailx;
//						left->ContourLefttaily = right->ContourLefttaily;
//						right->ContourLeftheadx = -1;
//						right->ContourLeftheady = -1;
//
//						//left->ContourLeft.insertBack(right->ContourLeft);
//						//right->ContourLeft.head = nullptr;
//						//
//						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
//						right->ContourLeftSubPixel.head = nullptr;
//						//[3]
//						right->IfActive = -1;
//						//
//						left->IfMajor = (left->IfMajor || right->IfMajor);
//						//
//						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
//						//
//						LeftPoints[valuetemp] = cv::Point(left->ContourLefttailx,left->ContourLefttaily);
//						//
//						if (valuetemp1 != -1) {
//							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
//							RightPoints.erase(RightPoints.begin() + valuetemp1);
//							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
//
//							//auto iLeftPoints = LeftPoints.begin();
//							//std::advance(iLeftPoints, valuetemp1);
//							//LeftPoints.erase(iLeftPoints);
//							//auto iRightPoints = RightPoints.begin();
//							//std::advance(iRightPoints, valuetemp1);
//							//RightPoints.erase(iRightPoints);
//							//auto iActiveContourIndexes = ActiveContourIndexes.begin();
//							//std::advance(iActiveContourIndexes, valuetemp1);
//							//ActiveContourIndexes.erase(iActiveContourIndexes);
//
//						}
//
//					}
//				}
//
//			}
//
//
//			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast.back();
//				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
//					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].end, runs_lastrow[valuetemp2].rownum);
//					int valuetemp_1 = ActiveContourIndexes[valuetemp];
//					//
//					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
//					if (lastfather_end - end_now >= 1) {
//						ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
//						ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
//
//						//ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now - 1);
//						//ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//						//
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx+1, end_thisruny);
//
//					}
//					else if (lastfather_end - end_now <= -1) {
//						ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
//						ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
//
//						//ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
//						//ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//						//
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
//
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
//						ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
//						//ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//						//
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
//					}
//					//
//					RightPoints[valuetemp] = cv::Point(end_thisrunx, end_thisruny);
//					//RightPoints[valuetemp].x = end_thisrunx;
//					//RightPoints[valuetemp].y = end_thisruny;
//				}
//			}
//
//
//
//
//			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
//			if (index_intersectionwithnext.size() == 0) {
//				/*【子轮廓联结】*/
//
//				//[2]找到p_left和p_right对应的轮廓索引
//				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrunx, start_thisruny)];
//				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny+1);
//
//
//				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrunx, end_thisruny)];
//				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrunx+1, end_thisruny + 1);
//
//
//				//[3]分析指向关系
//				if (index_contour_left == index_contour_right) {
//					//互相指向
//					//【-------------------------------------------------外轮廓完结------------------------------------------------】
//					left = ActiveContours.begin() + index_contour_left;
//					left->IfActive = 0;
//					left->type = 1;
//					//
//					DoneCount++;
//					//
//					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
//					if (valuetemp != -1) {
//						LeftPoints.erase(LeftPoints.begin() + valuetemp);
//						RightPoints.erase(RightPoints.begin() + valuetemp);
//						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
//
//						//auto iLeftPoints = LeftPoints.begin();
//						//std::advance(iLeftPoints, valuetemp);
//						//LeftPoints.erase(iLeftPoints);
//						//auto iRightPoints = RightPoints.begin();
//						//std::advance(iRightPoints, valuetemp);
//						//RightPoints.erase(iRightPoints);
//						//auto iActiveContourIndexes = ActiveContourIndexes.begin();
//						//std::advance(iActiveContourIndexes, valuetemp);
//						//ActiveContourIndexes.erase(iActiveContourIndexes);
//					}
//				}
//				else {
//					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//					//不互相指向(将右轮廓并入左轮廓)
//					left = ActiveContours.begin() + index_contour_left;
//					right = ActiveContours.begin() + index_contour_right;
//					//[1]处理轮廓
//					left->ContourLefttailx = right->ContourLefttailx;
//					left->ContourLefttaily = right->ContourLefttaily;
//					right->ContourLeftheadx = -1;
//					right->ContourLeftheady = -1;
//					//left->ContourLeft.insertBack(right->ContourLeft);
//					//right->ContourLeft.head = nullptr;
//					//
//
//					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
//					right->ContourLeftSubPixel.head = nullptr;
//					//[3]
//					right->IfActive = -1;
//					//
//					left->IfMajor = (left->IfMajor || right->IfMajor);
//					//right->clear();
//					//更新轮廓端点列表index_contour_right
//					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
//					LeftPoints[valuetemp].x = left->ContourLefttailx;
//					LeftPoints[valuetemp].y = left->ContourLefttaily;
//					//index_contour_left从活动轮廓索引中去除
//					if (valuetemp1 != -1) {
//						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
//						RightPoints.erase(RightPoints.begin() + valuetemp1);
//						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
//
//
//						//auto iLeftPoints = LeftPoints.begin();
//						//std::advance(iLeftPoints, valuetemp1);
//						//LeftPoints.erase(iLeftPoints);
//						//auto iRightPoints = RightPoints.begin();
//						//std::advance(iRightPoints, valuetemp1);
//						//RightPoints.erase(iRightPoints);
//						//auto iActiveContourIndexes = ActiveContourIndexes.begin();
//						//std::advance(iActiveContourIndexes, valuetemp1);
//						//ActiveContourIndexes.erase(iActiveContourIndexes);
//					}
//
//				}
//
//			}
//		}
//
//	}
//
//
//	//insInfo("GetContourByRegion2, %.3f ms", insTime2(&tm0));
//
//
//
//
//	///////////【4.整理最终的轮廓结果】
//	/*contour&  contouroutside, contour*& contoursinside, int& contoursinsidenum*/
//	contours.contoursinsidenum = DoneCount - 1;
//	contours.contourinside = new contour[DoneCount - 1];
//	//
//	int b;
//	int j;
//	int indexson = 0;
//	//
//	for (ContourSimple_new&element : ActiveContours) {
//		valuetemp++;
//		//[2-1]
//		if (element.IfActive != 0) {
//			//element.ContourLeft.releaseContoursLinkedList();
//			element.ContourLeftSubPixel.releaseContoursLinkedList();
//			continue;
//		}
//		//[2-2]
//		if (element.IfMajor == 1) {   //element.IfMajor==1
//			//[4.1]当前轮廓作为连通域的外轮廓，放在contours[0]
//			b = element.ContourLeftSubPixel.Size;
//			contours.contouroutside.contourlength = b;
//			contours.contouroutside.contour = new ccInsPoint[b];
//			//contours.contouroutside.contourx = new double[b];
//			//contours.contouroutside.contoury = new double[b];
//			j = 0;
//			while (element.ContourLeftSubPixel.head) {
//				contours.contouroutside.contour[j].X = element.ContourLeftSubPixel.head->datax + offset_x;
//				contours.contouroutside.contour[j].Y = element.ContourLeftSubPixel.head->datay + offset_y;
//				//contours.contouroutside.contourx[j] = element.ContourLeftSubPixel.head->datax + offset_x;
//				//contours.contouroutside.contoury[j] = element.ContourLeftSubPixel.head->datay + offset_y;
//				//
//				Nodecontour_int* temp = element.ContourLeftSubPixel.head;
//				element.ContourLeftSubPixel.head = temp->next;
//				element.ContourLeftSubPixel.Size--;
//				if (temp->prev) {
//					temp->prev = nullptr;
//				}
//				delete temp;
//				temp = nullptr;
//				j++;
//			}
//		}
//		else {
//			//[4.2]当前轮廓作为连通域的内轮廓
//			b = element.ContourLeftSubPixel.Size;
//			contours.contourinside[indexson].contourlength = b;
//			contours.contourinside[indexson].contour = new ccInsPoint[b];
//
//			//contours.contourinside[indexson].contourx = new double[b];
//			//contours.contourinside[indexson].contoury = new double[b];
//			j = 0;
//			while (element.ContourLeftSubPixel.head) {
//				contours.contourinside[indexson].contour[j].X = element.ContourLeftSubPixel.head->datax + offset_x;
//				contours.contourinside[indexson].contour[j].Y = element.ContourLeftSubPixel.head->datay + offset_y;
//
//				//contours.contourinside[indexson].contourx[j] = element.ContourLeftSubPixel.head->datax + offset_x;
//				//contours.contourinside[indexson].contoury[j] = element.ContourLeftSubPixel.head->datay + offset_y;
//				//
//				Nodecontour_int* temp = element.ContourLeftSubPixel.head;
//				element.ContourLeftSubPixel.head = temp->next;
//				element.ContourLeftSubPixel.Size--;
//				if (temp->prev) {
//					temp->prev = nullptr;
//				}
//				delete temp;
//				temp = nullptr;
//				j++;
//			}
//			indexson++;
//		}
//		//
//		//element.ContourLeft.releaseContoursLinkedList();
//	}
//
//
//	//insInfo("GetContourByRegion3, %.3f ms", insTime2(&tm0));
//
//	return;
//}
//








void  Getcontours::GetContourByRegion_Subpixel_new(Region& connections, contoursofregion& contours, int offset_x, int offset_y) {
	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourSimple_new> ActiveContours;
	vector<contourFeature> ContourFeatures;
	//

	//临时变量
	int runstarttemp = 0;
	int start_thisrunx, start_thisruny, end_thisrunx, end_thisruny;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;
	//
	int flag;


	/////////////【2.获取当前region的全部游程】
	int connectionscolsize = connections.col_informations.size();
	std::vector<std::vector<Run>> runs(connectionscolsize);       //行数---该行的所有游程
	for (int i = 0; i < connectionscolsize; i++) {
		int rowinform = connections.rowstart + i;
		for (int j = 0; j < connections.col_informations[i].size(); j += 2) {
			runs[i].push_back(Run(connections.col_informations[i][j], connections.col_informations[i][j + 1], rowinform));
		}
	}



	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<Run> runs_lastrow = {};
	std::vector<Run> runs_thisrow = {};
	std::vector<Run> runs_nextrow = runs[0];
	int flagbreak = 0;
	//
	std::vector<int> index_intersectionwithlast;
	std::vector<int> index_intersectionwithnext;
	//
	std::vector<int> index_intersectionwithnext___now;
	std::vector<int> index_intersectionwithnext___last;

	//
	//【3.1】
	int start_now, end_now;
	int index_contour_left, index_contour_right;
	std::vector<ContourSimple_new>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	//
	//
	for (int r = connections.rowstart; r <= connections.rowend; r++) {
		//【常用的临时变量抽取】
		int rownum_last = r - 1;
		int rownum_now = r;
		int rownum_next = r + 1;
		index_intersectionwithnext___last = index_intersectionwithnext___now;
		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
		//【1】提取
		//上一行
		runs_lastrow = runs_thisrow;
		auto runs_lastrow_begin = runs_lastrow.begin();
		//本行
		runs_thisrow = runs_nextrow;
		//下一行
		runs_nextrow.clear();
		if (r + 1 >= connections.rowstart && r + 1 <= connections.rowend) {
			runs_nextrow = runs[r - connections.rowstart + 1];
		}
		auto runs_nextrow_begin = runs_nextrow.begin();


		//【2】遍历本行所有游程
		for (int i = 0; i < runs_thisrow.size(); i++) {
			//【2-0】【常用的临时变量抽取】
			start_now = runs_thisrow[i].start;
			end_now = runs_thisrow[i].end;
			start_thisrunx = start_now;
			start_thisruny = rownum_now;
			end_thisrunx = end_now;
			end_thisruny = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (Run& element : runs_lastrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithlast.push_back(j);
				}
			}





			//[2]找出下一行与本行有交集的所有游程索引
			index_intersectionwithnext.clear();
			//[实现1]
			flagbreak = 0;
			j = -1;
			for (Run& element : runs_nextrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithnext.push_back(j);
					flagbreak = 1;
				}
			}
			if (flagbreak == 1) {
				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
			}
			else {
				index_intersectionwithnext___now[i * 2] = -1;
				index_intersectionwithnext___now[i * 2 + 1] = -1;
			}






			//[3]开始处理当前游程的轮廓关系

			//[3-1]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourSimple_new contournew;
				//
				contournew.ContourLeftheadx = end_thisrunx;
				contournew.ContourLeftheady = end_thisruny;
				contournew.ContourLefttailx = start_thisrunx;
				contournew.ContourLefttaily = start_thisruny;
				//
				contournew.ContourLeftSubPixel.Size = 0;
				contournew.ContourLeftSubPixel.insertBack__(end_thisrunx + 1, end_thisruny);
				contournew.ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
				//
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				if (ActiveContours.size() == 0) {
					contournew.IfMajor = 1;
				}
				else {
					contournew.IfMajor = 0;
				}
				//
				ContourFeatures.emplace_back(start_thisrunx, start_thisruny, end_thisrunx, end_thisruny, ActiveContours.size());
				//
				ActiveContours.emplace_back(contournew);
			}



			//[3-2]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourSimple_new contournew;
					//
					Run& rj = runs_nextrow[index_intersectionwithnext[j]];
					Run& rj1 = runs_nextrow[index_intersectionwithnext[j + 1]];
					//
					contournew.ContourLeftheadx = rj.end;
					contournew.ContourLeftheady = rj.rownum;
					contournew.ContourLefttailx = rj1.start;
					contournew.ContourLefttaily = rj1.rownum;
					//
					contournew.ContourLeftSubPixel.Size = 0;
					contournew.ContourLeftSubPixel.insertBack__(rj.end + 1, rj.rownum + 1);
					contournew.ContourLeftSubPixel.insertBack(rj.end + 1, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 2);
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					contournew.IfMajor = 0;
					//
					ContourFeatures.emplace_back(contournew.ContourLefttailx, contournew.ContourLefttaily, contournew.ContourLeftheadx, contournew.ContourLeftheady, ActiveContours.size());
					//
					ActiveContours.emplace_back(contournew);
				}
			}





			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					int valuetemp_1 = find_contour_left_index(ContourFeatures, runs_lastrow[valuetemp2].start, runs_lastrow[valuetemp2].rownum, start_thisrunx, start_thisruny);
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
					ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
					//
					if (firstfather___start - start_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);

					}
					else if (firstfather___start - start_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);

					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
					}
				}
			}



			//[3-4]交汇连通（当前游程与上一行有多个交集）
			if (index_intersectionwithlast.size() > 1) {
				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
				//当前数组下可能存在多组交汇连通
				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
					/*【子轮廓联结】*/
					//[1]
					Run& ra = runs_lastrow[index_intersectionwithlast[a]];
					Run& ra1 = runs_lastrow[index_intersectionwithlast[a + 1]];


					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = find_contour_left_index(ContourFeatures, ra1.start, ra1.rownum);
					//
					ActiveContours[index_contour_left].ContourLefttailx = ra1.start - 1;
					ActiveContours[index_contour_left].ContourLefttaily = rownum_now;
					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(ra1.start, rownum_now);
					//
					index_contour_right = find_contour_right_index(ContourFeatures, ra.end, ra.rownum);
					//
					ActiveContours[index_contour_left].ContourLeftheadx = ra.end + 1;
					ActiveContours[index_contour_left].ContourLeftheady = rownum_now;

					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(ra.end + 1, rownum_now);




					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						DoneCount++;
						//
						find_int_erase(ContourFeatures, index_contour_left);
					}
					else {
						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
						//不互相指向
						//[0]
						left = ActiveContours.begin() + index_contour_left;
						right = ActiveContours.begin() + index_contour_right;
						//[1]处理轮廓点集
						left->ContourLefttailx = right->ContourLefttailx;
						left->ContourLefttaily = right->ContourLefttaily;
						right->ContourLeftheadx = -1;
						right->ContourLeftheady = -1;
						//
						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
						right->ContourLeftSubPixel.head = nullptr;
						//[3]
						right->IfActive = -1;
						left->IfMajor = (left->IfMajor || right->IfMajor);
						//
						find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
						//
						//find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right, valuetemp1);
						//if (valuetemp1 != -1) {
						//	ContourFeatures.erase(ContourFeatures.begin() + valuetemp1);
						//}

					}
				}

			}


			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					int valuetemp_1 = find_contour_right_index(ContourFeatures, runs_lastrow[valuetemp2].end, runs_lastrow[valuetemp2].rownum, end_thisrunx, end_thisruny);
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					//
					ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
					ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
					//
					if (lastfather_end - end_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);

					}
					else if (lastfather_end - end_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
					}
				}
			}




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/

				//[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = find_contour_left_index(ContourFeatures, start_thisrunx, start_thisruny);
				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny + 1);
				//
				index_contour_right = find_contour_right_index(ContourFeatures, end_thisrunx, end_thisruny);
				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny + 1);


				//[3]分析指向关系
				if (index_contour_left == index_contour_right) {
					//互相指向
					//【-------------------------------------------------外轮廓完结------------------------------------------------】
					left = ActiveContours.begin() + index_contour_left;
					left->IfActive = 0;
					left->type = 1;
					//
					DoneCount++;
					//
					find_int_erase(ContourFeatures, index_contour_left);
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLefttailx = right->ContourLefttailx;
					left->ContourLefttaily = right->ContourLefttaily;
					right->ContourLeftheadx = -1;
					right->ContourLeftheady = -1;
					//
					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
					right->ContourLeftSubPixel.head = nullptr;
					//[3]
					right->IfActive = -1;
					//
					left->IfMajor = (left->IfMajor || right->IfMajor);
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
					// 
					//find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right, valuetemp1);
					//if (valuetemp1 != -1) {
					//	ContourFeatures.erase(ContourFeatures.begin() + valuetemp1);
					//}

				}

			}
		}

	}




	///////////【4.整理最终的轮廓结果】
	contours.contoursinsidenum = DoneCount - 1;
	contours.contourinside = new contour[DoneCount - 1];
	//
	int b;
	int j;
	int indexson = 0;
	//
	for (ContourSimple_new& element : ActiveContours) {
		//[2-1]
		if (element.IfActive != 0) {
			element.ContourLeftSubPixel.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		if (element.IfMajor == 1) {
			//[4.1]当前轮廓作为连通域的外轮廓，放在contours[0]
			b = element.ContourLeftSubPixel.Size;
			contours.contouroutside.contourlength = b;
			contours.contouroutside.contour = new ccInsPoint[b];
			j = 0;

			//【实现1】
			while (element.ContourLeftSubPixel.head) {
				contours.contouroutside.contour[j].X = element.ContourLeftSubPixel.head->datax + offset_x;
				contours.contouroutside.contour[j++].Y = element.ContourLeftSubPixel.head->datay + offset_y;
				//
				Nodecontour_int* temp = element.ContourLeftSubPixel.head;
				element.ContourLeftSubPixel.head = temp->next;
				element.ContourLeftSubPixel.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
			}

		}
		else {
			//[4.2]当前轮廓作为连通域的内轮廓
			b = element.ContourLeftSubPixel.Size;
			contours.contourinside[indexson].contourlength = b;
			contours.contourinside[indexson].contour = new ccInsPoint[b];
			j = 0;

			//【实现1】
			while (element.ContourLeftSubPixel.head) {
				contours.contourinside[indexson].contour[j].X = element.ContourLeftSubPixel.head->datax + offset_x;
				contours.contourinside[indexson].contour[j++].Y = element.ContourLeftSubPixel.head->datay + offset_y;
				//
				Nodecontour_int* temp = element.ContourLeftSubPixel.head;
				element.ContourLeftSubPixel.head = temp->next;
				element.ContourLeftSubPixel.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
			}
			indexson++;
		}
		//element.ContourLeftSubPixel.releaseContoursLinkedList();
	}


	
	return;
}
