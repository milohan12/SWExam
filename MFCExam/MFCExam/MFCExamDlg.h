
// MFCExamDlg.h: 헤더 파일
//

#include "DlgImage.h"

#pragma once
#include <vector>


// CMFCExamDlg 대화 상자
class CMFCExamDlg : public CDialogEx
{
// 생성입니다.
public:
	CMFCExamDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCEXAM_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
	afx_msg void OnTimer(UINT_PTR nIDEvent);

// Dialog
private:
	CDlgImage* m_pDlgImage = nullptr;
	int m_nDlgYInterval = 30;
	// 클릭한 지점의 반지름
	int m_nClickSphereRadius = DEFAULT_RADIUS_CLICK;
	// 최종 원의 반지름
	int m_nResultSphere_Radius = DEFAULT_RADIUS_RESULT;

	std::vector<CPoint*> m_randomPointResults;
	int m_nPlayIndex = 0;
	bool m_bRandomReady = false;

public :
	std::vector<CPoint*> GetRandomPointData(int nVectorSize);
	void ResetPointData();
	void InsertPointData(int nIndex, CPoint ptPoint);
	void InsertPointData(CPoint ptPoint_00, CPoint ptPoint_01, CPoint ptPoint_02);
	void ApplyRandomPointSet(CPoint* pPoints, int nLoopCount);

public :
	int GetClickSphereRadius()
	{
		//UpdateData(true);
		return m_nClickSphereRadius;
	}

	int GetResultSphereRadius()
	{
		//UpdateData(true);
		return m_nResultSphere_Radius;
	}
public:
	afx_msg void OnBnClickedBtnReset();

	afx_msg void OnEnChangeEdit_ResultRadius();
//	afx_msg void OnEnChangeEdit_ClickRadius();
	afx_msg void OnBnClickedBtnRandomMove();
	afx_msg void OnDestroy();
	afx_msg void OnEnChangeEdit_ClickRadius();
};
