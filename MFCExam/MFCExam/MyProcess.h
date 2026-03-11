#pragma once

// CMyProcess 명령 대상

#include <vector>

class CMyProcess : public CObject
{
public:
	CMyProcess();
	virtual ~CMyProcess();

	std::vector<CPoint*> GetRandomPoint(int nVectorSize);
};


