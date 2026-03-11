
// MFCExamDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "MFCExam.h"
#include "MFCExamDlg.h"
#include "afxdialogex.h"
#include "MyProcess.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif



// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CMFCExamDlg 대화 상자


CMFCExamDlg::CMFCExamDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFCEXAM_DIALOG, pParent)
	, m_nClickSphereRadius(0)
	, m_nResultSphere_Radius(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCExamDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_CLICK_RADIUS, m_nClickSphereRadius);
	DDX_Text(pDX, IDC_EDIT2, m_nResultSphere_Radius);
}

BEGIN_MESSAGE_MAP(CMFCExamDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_RESET, &CMFCExamDlg::OnBnClickedBtnReset)
	ON_EN_CHANGE(IDC_EDIT2, &CMFCExamDlg::OnEnChangeEdit_ResultRadius)
	ON_BN_CLICKED(IDC_BTN_RANDOM_MOVE, &CMFCExamDlg::OnBnClickedBtnRandomMove)
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_EN_CHANGE(IDC_EDIT_CLICK_RADIUS, &CMFCExamDlg::OnEnChangeEdit_ClickRadius)
END_MESSAGE_MAP()


// CMFCExamDlg 메시지 처리기

BOOL CMFCExamDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	
	m_nClickSphereRadius = DEFAULT_RADIUS_CLICK;
	m_nResultSphere_Radius = DEFAULT_RADIUS_RESULT;

	UpdateData(false);

	m_pDlgImage = new CDlgImage(this);
	m_pDlgImage->Create(IDD_DRAWDIALOG, this);
	m_pDlgImage->MoveWindow(0, m_nDlgYInterval, CHILD_X_SIZE, CHILD_Y_SIZE);
	m_pDlgImage->ShowWindow(SW_SHOW);


	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CMFCExamDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CMFCExamDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CMFCExamDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void threadProcess(CWnd* pParent, std::vector<CPoint*>* ppPtPoint, int nVectorSize)
{
	CMFCExamDlg* pDlg = (CMFCExamDlg*)pParent;

	if (nullptr == pDlg)
		return;

	*ppPtPoint = pDlg->GetRandomPointData(nVectorSize);
}

#include <thread>
#include <chrono>
std::vector<CPoint*> CMFCExamDlg::GetRandomPointData(int nVectorSize)
{
	auto start = std::chrono::system_clock::now();

	CMyProcess process;
	std::vector<CPoint*> nRet = process.GetRandomPoint(nVectorSize);

	auto end = std::chrono::system_clock::now();
	auto millisec = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	return nRet;
}

void CMFCExamDlg::ResetPointData()
{
	CString strPoint;
	strPoint.Format(_T("(%d, %d)"), 0, 0);

	SetDlgItemText(IDC_FIRST_POINT, strPoint);
	SetDlgItemText(IDC_SECOND_POINT, strPoint);
	SetDlgItemText(IDC_THIRD_POINT, strPoint);
}

void CMFCExamDlg::InsertPointData(int nIndex, CPoint ptPoint)
{
	CString strPoint;
	strPoint.Format(_T("(%d, %d)"), ptPoint.x, ptPoint.y);

	switch (nIndex)
	{
	case 0 :
		SetDlgItemText(IDC_FIRST_POINT, strPoint);
		break;
	case 1 :
		SetDlgItemText(IDC_SECOND_POINT, strPoint);
		break;
	case 2 :
		SetDlgItemText(IDC_THIRD_POINT, strPoint);
		break;
	}
}

void CMFCExamDlg::InsertPointData(CPoint ptPoint_00, CPoint ptPoint_01, CPoint ptPoint_02)
{
	CString strPoint;

	strPoint.Format(_T("(%d, %d)"), ptPoint_00.x, ptPoint_00.y);
	SetDlgItemText(IDC_FIRST_POINT, strPoint);

	strPoint.Format(_T("(%d, %d)"), ptPoint_01.x, ptPoint_01.y);
	SetDlgItemText(IDC_SECOND_POINT, strPoint);

	strPoint.Format(_T("(%d, %d)"), ptPoint_02.x, ptPoint_02.y);
	SetDlgItemText(IDC_THIRD_POINT, strPoint);
}

void CMFCExamDlg::ApplyRandomPointSet(CPoint* pPoints, int nLoopCount)
{
	if (m_pDlgImage == nullptr || pPoints == nullptr)
		return;

	m_pDlgImage->MakePointDataFromParent(
		pPoints[0], pPoints[1], pPoints[2], nLoopCount, m_nClickSphereRadius);

	InsertPointData(pPoints[0], pPoints[1], pPoints[2]);

	m_pDlgImage->Invalidate(false);
}

void CMFCExamDlg::OnBnClickedBtnReset()
{
	// 랜덤 재생 중단
	KillTimer(1);

	m_bRandomReady = false;
	m_nPlayIndex = 0;

	// 랜덤 좌표 메모리 해제
	for (int i = 0; i < (int)m_randomPointResults.size(); ++i)
	{
		delete[] m_randomPointResults[i];
		m_randomPointResults[i] = nullptr;
	}
	m_randomPointResults.clear();

	// UI 초기화
	m_pDlgImage->ResetCircleData();
	ResetPointData();
}

void CMFCExamDlg::OnEnChangeEdit_ClickRadius()
{
	UpdateData(TRUE);
	m_pDlgImage->Invalidate();
}

void CMFCExamDlg::OnEnChangeEdit_ResultRadius()
{
	UpdateData(TRUE);
	m_pDlgImage->Invalidate();
}


void CMFCExamDlg::OnBnClickedBtnRandomMove()
{
	// 이전 결과 정리
	for (int i = 0; i < (int)m_randomPointResults.size(); ++i)
	{
		delete[] m_randomPointResults[i];
		m_randomPointResults[i] = nullptr;
	}
	m_randomPointResults.clear();

	std::vector<CPoint*> randomPointResults_thread1;
	std::vector<CPoint*> randomPointResults_thread2;

	m_nPlayIndex = 0;
	m_bRandomReady = false;

	int threadVectorSize = MAX_RANDOMCOUNT / 2;

	std::thread thread1(threadProcess, this, &randomPointResults_thread1, threadVectorSize);
	std::thread thread2(threadProcess, this, &randomPointResults_thread2, threadVectorSize);

	thread1.join();
	thread2.join();

	for (int i = 0; i < randomPointResults_thread1.size(); ++i)
		m_randomPointResults.push_back(randomPointResults_thread1[i]);

	for (int i = 0; i < randomPointResults_thread2.size(); ++i)
		m_randomPointResults.push_back(randomPointResults_thread2[i]);

	m_bRandomReady = true;

	SetTimer(1, 500, NULL);
}

void CMFCExamDlg::OnTimer(UINT_PTR nIDEvent)
{
	CDialogEx::OnTimer(nIDEvent);

	if (nIDEvent != 1)
		return;

	if (!m_bRandomReady)
		return;

	if (m_nPlayIndex >= (int)m_randomPointResults.size())
	{
		m_pDlgImage->OnFinishedMakeeRandomPoint();
		m_pDlgImage->Invalidate();

		KillTimer(1);

		for (int i = 0; i < (int)m_randomPointResults.size(); ++i)
		{
			delete[] m_randomPointResults[i];
			m_randomPointResults[i] = nullptr;
		}

		m_randomPointResults.clear();
		m_nPlayIndex = 0;
		m_bRandomReady = false;

		return;
	}

	ApplyRandomPointSet(m_randomPointResults[m_nPlayIndex], m_nPlayIndex);
	++m_nPlayIndex;
}


void CMFCExamDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	KillTimer(1);

	for (int i = 0; i < (int)m_randomPointResults.size(); ++i)
	{
		delete[] m_randomPointResults[i];
		m_randomPointResults[i] = nullptr;
	}
	m_randomPointResults.clear();

	if (m_pDlgImage)
	{
		if (::IsWindow(m_pDlgImage->GetSafeHwnd()))
			m_pDlgImage->DestroyWindow();

		delete m_pDlgImage;
		m_pDlgImage = nullptr;
	}
}


