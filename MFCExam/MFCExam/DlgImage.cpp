// DlgImage.cpp: 구현 파일
//

#include "pch.h"
#include "MFCExam.h"
#include "afxdialogex.h"
#include "DlgImage.h"
#include "MFCExamDlg.h"

// CDlgImage 대화 상자

IMPLEMENT_DYNAMIC(CDlgImage, CDialogEx)

CDlgImage::CDlgImage(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DlgImage, pParent)
{
	m_pParent = pParent;
}

CDlgImage::~CDlgImage()
{
}

void CDlgImage::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDlgImage, CDialogEx)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()



// CDlgImage 메시지 처리기

BOOL CDlgImage::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_strInfoArray = new CString[MAX_POINTCOUNT];

	for (int i = 0; i < MAX_POINTCOUNT; i++)
	{
		CString str;
		str.Format(_T("%d 번째 클릭"), i + 1);
		m_strInfoArray[i] = str;
	}

	MoveWindow(0, 0, CHILD_X_SIZE, CHILD_Y_SIZE);

	InitImage();

	return TRUE;
}

void CDlgImage::OnPaint()
{
	CPaintDC dc(this);

	CMFCExamDlg* pDlg = (CMFCExamDlg*)m_pParent;

	if (nullptr == pDlg)
		return;

	unsigned char* fm = (unsigned char*)m_image.GetBits();

	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();
	int nResultSphereRadius = pDlg->GetResultSphereRadius();

	// 버퍼 초기화
	memset(fm, 0xff, nWidth * nHeight);

	for (int i = 0; i < m_nClickCount && i < MAX_POINTCOUNT; ++i)
	{
		DrawCircle(fm, m_pt[i].x, m_pt[i].y, m_nRadiusArray[i], 60);
	}

	if (m_nClickCount >= MAX_POINTCOUNT)
	{
		double centerX = 0.0;
		double centerY = 0.0;
		double radius = nResultSphereRadius;

		bool bSuccess = GetCircleFromThreePoints(
			m_pt[0].x, m_pt[0].y,
			m_pt[1].x, m_pt[1].y,
			m_pt[2].x, m_pt[2].y,
			centerX, centerY, radius);

		if (bSuccess)
		{
			DrawCircleOutline(fm, (int)centerX, (int)centerY,
				radius, nResultSphereRadius, 120);
		}
	}

	if (!m_image.IsNull())
	{
		m_image.Draw(dc, 0, 0);
	}


	CRect rc(0, 0, 250, 30);
	dc.FillSolidRect(&rc, RGB(255, 255, 255));
	dc.SetTextColor(RGB(30, 30, 30));
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strClickInfo, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}


void CDlgImage::InitImage()
{
	CRect rect;
	GetClientRect(&rect);

	int nWidth = rect.Width();
	int nHeight = rect.Height();
	int nBpp = 8;

	m_image.Create(nWidth, -nHeight, nBpp);

	if (nBpp == 8)
	{
		static RGBQUAD rgb[256];
		for (int i = 0; i < 256; ++i)
		{
			rgb[i].rgbRed = i;
			rgb[i].rgbGreen = i;
			rgb[i].rgbBlue = i;
		}
		m_image.SetColorTable(0, 256, rgb);
	}

	unsigned char* fm = (unsigned char*)m_image.GetBits();
	memset(fm, 0xff, nWidth * nHeight);
}




bool CDlgImage::IsInCircle(int i, int j, int nCenterX, int nCenterY, int nRadius)
{
	double dX = i - nCenterX;
	double dY = j - nCenterY;
	double dDist = dX * dX + dY * dY;

	return dDist < (double)nRadius * nRadius;
}


void CDlgImage::DrawCircle(unsigned char* fm, int x, int y, int nRadius, int nGray)
{
	int nPitch = m_image.GetPitch();
	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();

	for (int j = y - nRadius; j < y + nRadius; ++j)
	{
		for (int i = x - nRadius; i < x + nRadius; ++i)
		{
			if (i < 0 || i >= nWidth || j < 0 || j >= nHeight)
				continue;

			if (IsInCircle(i, j, x, y, nRadius))
			{
				fm[j * nPitch + i] = (unsigned char)nGray;
			}
		}
	}
}

void CDlgImage::DrawCircleOutline(unsigned char* fm, int x, int y, int nRadius,
	int nThickness,int nGray)
{
	int nPitch = m_image.GetPitch();
	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();

	for (int j = y - nRadius - nThickness; j <= y + nRadius + nThickness; ++j)
	{
		for (int i = x - nRadius - nThickness; i <= x + nRadius + nThickness; ++i)
		{
			if (i < 0 || i >= nWidth || j < 0 || j >= nHeight)
				continue;

			int dx = i - x;
			int dy = j - y;
			double dist = sqrt((double)(dx * dx + dy * dy));

			if (dist >= nRadius - nThickness && dist <= nRadius + nThickness)
			{
				fm[j * nPitch + i] = (unsigned char)nGray;
			}
		}
	}
}


bool CDlgImage::GetCircleFromThreePoints(int x1, int y1, int x2, int y2, int x3, int y3, double& centerX, double& centerY, double& radius)
{
	double d = 2.0 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));

	if (fabs(d) < 0.000001)
		return false;

	double x1Sq = (double)x1 * x1 + (double)y1 * y1;
	double x2Sq = (double)x2 * x2 + (double)y2 * y2;
	double x3Sq = (double)x3 * x3 + (double)y3 * y3;

	centerX = (x1Sq * (y2 - y3) + x2Sq * (y3 - y1) + x3Sq * (y1 - y2)) / d;
	centerY = (x1Sq * (x3 - x2) + x2Sq * (x1 - x3) + x3Sq * (x2 - x1)) / d;

	double dx = centerX - x1;
	double dy = centerY - y1;
	radius = sqrt(dx * dx + dy * dy);

	return true;
}

void CDlgImage::ResetCircleData()
{
	for (int i = 0; i < MAX_POINTCOUNT; ++i)
	{
		m_pt[i].x = 0;
		m_pt[i].y = 0;
	}
	m_nClickCount = 0;
	m_strClickInfo = _T("첫 점을 생성할 곳을 클릭해주세요.");

	Invalidate();
}




void CDlgImage::MakePointDataFromParent(CPoint ptPoint_00, 
	CPoint ptPoint_01,
	CPoint ptPoint_02,
	int nLoopCount,
	int nSphereRadius)
{
	CMFCExamDlg* pDlg = (CMFCExamDlg*)m_pParent;

	if (nullptr == pDlg)
		return;

	m_nRadiusArray[0] = m_nRadiusArray[1] = m_nRadiusArray[2] = nSphereRadius;

	m_strClickInfo.Format(_T("%d 번째 원 생성 중.."), nLoopCount + 1);
	m_pt[0] = ptPoint_00;
	m_pt[1] = ptPoint_01;
	m_pt[2] = ptPoint_02;
	m_nClickCount = MAX_POINTCOUNT;
}

void CDlgImage::OnFinishedMakeeRandomPoint()
{
	m_strClickInfo = _T("생성 완료.");
}

void CDlgImage::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialogEx::OnLButtonDown(nFlags, point);

	CMFCExamDlg* pDlg = (CMFCExamDlg*)m_pParent;

	if (nullptr == pDlg)
		return;

	if (m_nClickCount >= 0 && m_nClickCount < MAX_POINTCOUNT)
	{
		m_nRadiusArray[m_nClickCount] = pDlg->GetClickSphereRadius();
		m_strClickInfo = m_strInfoArray[m_nClickCount];
		m_pt[m_nClickCount] = point;
		pDlg->InsertPointData(m_nClickCount, m_pt[m_nClickCount]);
		++m_nClickCount;
	}
	else
	{
		for (int i = 0; i < MAX_POINTCOUNT; ++i)
		{
			int dx = point.x - m_pt[i].x;
			int dy = point.y - m_pt[i].y;

			if (dx * dx + dy * dy <= 25)   // 5 * 5
			{
				m_nDragIndex = i;   // 선택된 점
				m_bDragging = true;
				SetCapture();       // 마우스 캡처 (드래그용)
				break;
			}
		}
	}


	Invalidate(false);
}


void CDlgImage::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDragging)
	{
		m_bDragging = false;
		m_nDragIndex = -1;
		ReleaseCapture();
	}

	CDialogEx::OnLButtonUp(nFlags, point);
}

void CDlgImage::OnMouseMove(UINT nFlags, CPoint point)
{
	CMFCExamDlg* pDlg = (CMFCExamDlg*)m_pParent;

	if (nullptr == pDlg)
		return;

	if (m_bDragging && m_nDragIndex >= 0 && m_nDragIndex < MAX_POINTCOUNT)
	{
		m_pt[m_nDragIndex] = point;
		pDlg->InsertPointData(m_nDragIndex, point);
		Invalidate(FALSE);
	}

	CDialogEx::OnMouseMove(nFlags, point);
}


void CDlgImage::OnDestroy()
{
	CDialogEx::OnDestroy();

	if (m_strInfoArray != nullptr)
	{
		delete[] m_strInfoArray;
		m_strInfoArray = nullptr;
	}

	if (m_image)
	{
		m_image.Destroy();
	}
}
