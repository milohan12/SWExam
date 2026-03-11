// MyProcess.cpp: 구현 파일
//

#include "pch.h"
#include "MFCExam.h"
#include "MyProcess.h"


// CMyProcess

CMyProcess::CMyProcess()
{
}

CMyProcess::~CMyProcess()
{
}

std::vector<CPoint*> CMyProcess::GetRandomPoint(int nVectorSize)
{
	std::vector<CPoint*> vecRandomPoint;


	for (int j = 0; j < nVectorSize; ++j)
	{
		CPoint* randomPoint = new CPoint[MAX_POINTCOUNT];

		for (int i = 0; i < MAX_POINTCOUNT; ++i)
		{

			randomPoint[i].x = rand() % CHILD_X_SIZE;
			randomPoint[i].y = rand() % CHILD_Y_SIZE;
		}

		vecRandomPoint.push_back(randomPoint);
	}

	return vecRandomPoint;
}


// CMyProcess 멤버 함수
