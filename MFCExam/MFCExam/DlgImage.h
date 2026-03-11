#pragma once
#include "afxdialogex.h"

// CDlgImage 대화 상자

class CDlgImage : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgImage)

public:
	CDlgImage(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDlgImage();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DlgImage };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	
private:
	CWnd* m_pParent;
	CImage m_image;

	CString* m_strInfoArray = nullptr;
	CPoint m_pt[MAX_POINTCOUNT];
	int m_nRadiusArray[MAX_POINTCOUNT];
	int m_nClickCount = 0;

	bool m_bDragging = false;
	int m_nDragIndex = -1;

	int m_nPointRadius = 5;
	CString m_strClickInfo = _T("첫 점을 생성할 곳을 클릭해주세요.");

private:
	void InitImage();

private:
	void DrawCircle(unsigned char* fm, int x, int y, int nRadius, int nGray);
	void DrawCircleOutline(unsigned char* fm, int x, int y, int nRadius, int nThickness, int nGray);
	bool IsInCircle(int i, int j, int nCenterX, int nCenterY, int nRadius);
	bool GetCircleFromThreePoints(int x1, int y1, int x2, int y2, int x3, int y3, double& centerX, double& centerY, double& radius);

public :
	void ResetCircleData();
	void MakePointDataFromParent(CPoint ptPoint_00, CPoint ptPoint_01, CPoint ptPoint_02,
		int nLoopCount, int nSphereRadiu);
	void OnFinishedMakeeRandomPoint();

public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
};
