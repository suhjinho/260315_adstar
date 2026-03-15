
// image_transferDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "image_transfer.h"
#include "image_transferDlg.h"
#include "afxdialogex.h"
#include <Dbt.h>

/*
CMD(4byte):Length:DATA
*/



DEFINE_GUID(GUID_ADC_ADSTAR_USB, 
	0xb91d9e33, 0x6927, 0x4b4d, 0xa4, 0xd, 0x48, 0x4c, 0x31, 0x2b, 0x8c, 0x26);
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// Cimage_transferDlg 대화 상자




Cimage_transferDlg::Cimage_transferDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(Cimage_transferDlg::IDD, pParent)
	,m_bConnected(FALSE)
	,m_bDeviceDetected(FALSE)

{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void Cimage_transferDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCBUTTON1, m_btnConnect);
	DDX_Control(pDX, IDC_MFCBUTTON2, m_btnTransfer);
	DDX_Control(pDX, IDC_MFCEDITBROWSE1, m_editFile);
	DDX_Control(pDX, IDC_STATIC_DEVICE, m_staticDevice);
	DDX_Control(pDX, IDC_BUTTON1, m_btnClear);
}

BEGIN_MESSAGE_MAP(Cimage_transferDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_MFCBUTTON1, &Cimage_transferDlg::OnBnClickedMfcbuttonConnect)
	ON_BN_CLICKED(IDC_MFCBUTTON2, &Cimage_transferDlg::OnBnClickedMfcbuttonTransfer)
	ON_WM_DEVICECHANGE()
	ON_BN_CLICKED(IDC_BUTTON1, &Cimage_transferDlg::OnBnClickedButton1)
END_MESSAGE_MAP()


// Cimage_transferDlg 메시지 처리기

BOOL Cimage_transferDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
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

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	m_editFile.EnableFileBrowseButton(NULL,_T("Bitmap Image File(*.bmp)|*bmp||"));
	m_btnTransfer.EnableWindow(FALSE);
	m_btnClear.EnableWindow(FALSE);
	
	if(m_usb.Open((LPGUID)&GUID_ADC_ADSTAR_USB)==TRUE)
	{
		m_staticDevice.SetWindowText(_T("Device Status : detected "));
		m_usb.Close();
		m_btnConnect.EnableWindow(TRUE);
	}
	else
	{
		m_staticDevice.SetWindowText(_T("Device Status : not detected yet"));
		m_btnConnect.EnableWindow(FALSE);
	}

	//register device
	DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
	HDEVNOTIFY DeviceNotificationHandle; 

	DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
	DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	DevBroadcastDeviceInterface.dbcc_classguid = GUID_ADC_ADSTAR_USB;              //해당 장치의 GUID

	DeviceNotificationHandle =
		RegisterDeviceNotification(m_hWnd, &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
	//end register device

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void Cimage_transferDlg::OnSysCommand(UINT nID, LPARAM lParam)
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
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void Cimage_transferDlg::OnPaint()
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
HCURSOR Cimage_transferDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void Cimage_transferDlg::OnBnClickedMfcbuttonConnect()
{
	if(m_bConnected==FALSE)
	{
		if(m_usb.Open((LPGUID)&GUID_ADC_ADSTAR_USB)==TRUE)
		{
			if(GetTargetInfo())
			{
				m_bConnected=TRUE;
				m_btnConnect.SetWindowText(_T("Disconnect"));
				m_btnTransfer.EnableWindow(TRUE);
				m_btnClear.EnableWindow(TRUE);
				return;
			}
			m_usb.Close();
		}
	}
	else
	{
		m_usb.Close();
		m_bConnected=FALSE;
		m_btnConnect.SetWindowText(_T("Connect"));
		m_btnTransfer.EnableWindow(FALSE);
		m_btnClear.EnableWindow(FALSE);
	}
}

BOOL Cimage_transferDlg::GetTargetInfo()
{
	DWORD cmd[4];
	DWORD resp[4];
	DWORD nRW;
	cmd[0] = CMD_GET_INFO;

	if(m_usb.Write(cmd,4,&nRW)==TRUE)
	{
		if(m_usb.Read(resp,12,&nRW)==TRUE)
		{
			m_targetinfo.w = resp[0];
			m_targetinfo.h = resp[1];
			m_targetinfo.bpp = resp[2];
			return TRUE;
		}
	}
	return FALSE;
}

void Cimage_transferDlg::OnBnClickedMfcbuttonTransfer()
{
	CString strfname;
	m_editFile.GetWindowText(strfname);
	if(strfname.IsEmpty())
	{
		AfxMessageBox(_T("Please select BMP Image FIle"),MB_ICONERROR);
		return;
	}
	download();
}

BOOL Cimage_transferDlg::OnDeviceChange(UINT nEventType, DWORD_PTR dwData)
{
	switch (nEventType)
	{
	case DBT_DEVICEARRIVAL:
		m_staticDevice.SetWindowText(_T("Device Status : device detected "));
		m_btnConnect.EnableWindow(TRUE);
		break;

	case DBT_DEVICEREMOVECOMPLETE:
		m_staticDevice.SetWindowText(_T("Device Status : not detected yet"));
		m_btnConnect.EnableWindow(FALSE);
		break;
	default:
		TRACE("nEVentType = %d",nEventType);
	}
	return TRUE;
}


void Cimage_transferDlg::OnBnClickedButton1()
{
	DWORD cmd[64/4];
	DWORD nWrite;
	cmd[0]=CMD_CLEAR;
	m_usb.Write(cmd,4,&nWrite);
}
