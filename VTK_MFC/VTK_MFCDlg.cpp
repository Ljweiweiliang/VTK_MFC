
// 000MFCDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "VTK_MFC.h"
#include "VTK_MFCDlg.h"
#include "afxdialogex.h"
#include "resource.h"
#include "CommonData.h"
#include <iostream>
#include <thread>
#include <mutex>
#ifdef _DEBUG
#define new DEBUG_NEW
#endif




// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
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


// CMy000MFCDlg 对话框



CMy000MFCDlg::CMy000MFCDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MY000MFC_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

}

void CMy000MFCDlg::OnCancel() {
	// 自定义逻辑（例如提示用户）
	/*if (MessageBox(_T("确定要退出吗？"), _T("提示"), MB_YESNO) == IDYES) {
		
	}*/
	
	::ExitProcess(0);
	CDialogEx::OnCancel();  // 必须调用基类方法

}


void CMy000MFCDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
}

BEGIN_MESSAGE_MAP(CMy000MFCDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN1, &CMy000MFCDlg::OnBnClickedBtn1)
	ON_BN_CLICKED(IDC_ReadFile, &CMy000MFCDlg::OnBnClickedReadfile)
	ON_BN_CLICKED(IDC_VolumeRender, &CMy000MFCDlg::OnBnClickedVolumerender)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_HSCROLL()
	ON_WM_TIMER()
	
	
END_MESSAGE_MAP()


// CMy000MFCDlg 消息处理程序

BOOL CMy000MFCDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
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

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标
	// TODO: 在此添加额外的初始化代码
	/*AllocConsole();
	freopen("CONOUT$", "w", stdout);
	std::cout << "调试输出窗口已打开" << std::endl;*/

	CRect rect;
	GetWindowRect(&rect);
	

	CWnd* pWnd = GetWindow(GW_CHILD);//获取子窗体  
	
	
	
	

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}





void CMy000MFCDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
	//动态调整整个窗口
	//if ()
	//{
	//	CRect dlgNow;
	//	GetWindowRect(&dlgNow);
	//	POSITION pos = m_listRect.GetHeadPosition();//第一个保存的是对话框的Rect  

	//	CRect dlgSaved;
	//	dlgSaved = m_listRect.GetNext(pos);
	//	ScreenToClient(dlgNow);

	//	float x = dlgNow.Width() * 1.0 / dlgSaved.Width();//根据当前和之前保存的对话框的宽高求比例  
	//	float y = dlgNow.Height()  *1.0 / dlgSaved.Height();
	//	ClientToScreen(dlgNow);
	//	CRect childSaved;
	//	CWnd* pWnd = GetWindow(GW_CHILD);
	//	while (pWnd)
	//	{
	//		childSaved = m_listRect.GetNext(pos);//依次获取子窗体的Rect  
	//		childSaved.left = dlgNow.left + (childSaved.left - dlgSaved.left)*x;//根据比例调整控件上下左右距离对话框的距离  
	//		childSaved.right = dlgNow.right + (childSaved.right - dlgSaved.right)*x;
	//		childSaved.top = dlgNow.top + (childSaved.top - dlgSaved.top)*y;
	//		childSaved.bottom = dlgNow.bottom + (childSaved.bottom - dlgSaved.bottom)*y;
	//		ScreenToClient(childSaved);
	//		pWnd->MoveWindow(childSaved);
	//		pWnd = pWnd->GetNextWindow();
	//	}
	//}

	////获取显示控件，用于动态调整渲染窗口大小
	//CWnd* pPic = GetDlgItem(IDC_PIC1);
	//if (pPic && ::IsWindow(pPic->m_hWnd)) {
	//	CRect rect;
	//	pPic->GetClientRect(&rect);

	//	int width = rect.Width();
	//	int height = rect.Height();
	//	

	//	// 设置 VTK 渲染窗口大小
	//	/*if (renWin) {
	//		renWin->SetSize(width, height);
	//		renWin->Render();
	//	}*/
	
}


void CMy000MFCDlg::OnSysCommand(UINT nID, LPARAM lParam)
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



void CMy000MFCDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}


HCURSOR CMy000MFCDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CMy000MFCDlg::OnBnClickedBtn1()
{
	
}


void CMy000MFCDlg::OnBnClickedReadfile()
{
	// TODO: 在此添加控件通知处理程序代码
	//CString strFilter =
	//	_T("所有文件 (*.*)|*.*||")
	//	_T("所有支持的文件|*.jpg;*.jpeg;*.png;*.bmp;*.raw;*.vtk|")
	//	_T("图像文件 (*.jpg, *.jpeg, *.png, *.bmp)|*.jpg;*.jpeg;*.png;*.bmp|")
	//	_T("RAW 文件 (*.raw)|*.raw|")
	//	_T("VTK 文件 (*.vtk)|*.vtk|");

	//// 创建文件对话框
	//CFileDialog fileDlg(
	//	TRUE,                           // TRUE 为打开对话框，FALSE 为保存对话框
	//	NULL,                           // 默认扩展名（NULL 表示无）
	//	NULL,                           // 初始文件名
	//	OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, // 标志：文件必须存在
	//	strFilter,                      // 文件过滤器
	//	this                            // 父窗口
	//);
	//// 显示对话框并获取用户选择
	//if (fileDlg.DoModal() == IDOK) 
	//{
	//	filePath = fileDlg.GetPathName();  // 获取完整文件路径
	//}

	CFolderPickerDialog folderDlg;

	// 显示对话框并获取用户选择
	if (folderDlg.DoModal() == IDOK)
	{
		filePath = folderDlg.GetFolderPath();  // 获取选中的文件夹路径
	}
	

}


class MouseEnterCallback : public vtkCommand {
public:
	static MouseEnterCallback* New() { return new MouseEnterCallback; }

	void Execute(vtkObject* caller, unsigned long eventId, void* callData) override {
		if (eventId == vtkCommand::MouseMoveEvent) {
			vtkRenderWindowInteractor* interactor = static_cast<vtkRenderWindowInteractor*>(caller);
			int* pos = interactor->GetEventPosition();
			vtkRenderer* currentRenderer = interactor->FindPokedRenderer(pos[0], pos[1]);

			// 检查是否从当前渲染器离开
			if (lastRenderer_ && lastRenderer_ != currentRenderer) {
				if (lastRenderer_ == renderer_) {
					imagePlaneX->Off();
					imagePlaneY->Off();
					imagePlaneZ->Off();
				}
			}

			// 检查是否进入目标渲染器
			if (currentRenderer == renderer_) {
			
				imagePlaneX->On();
				imagePlaneY->On();
				imagePlaneZ->On();
				imagePlaneX->GetTexturePlaneProperty()->SetOpacity(0.2);
				imagePlaneX->GetTexturePlaneProperty()->SetOpacity(0.2);
				imagePlaneX->GetTexturePlaneProperty()->SetOpacity(0.2);
			}

			lastRenderer_ = currentRenderer; // 更新上一次渲染器
			renderWindow->Render();
		}
	}
	vtkImagePlaneWidget* imagePlaneX;
	vtkImagePlaneWidget* imagePlaneY;
	vtkImagePlaneWidget* imagePlaneZ;
	vtkRenderer* renderer_;
	vtkRenderWindow* renderWindow;
private:
	vtkRenderer* lastRenderer_ = nullptr; // 记录上一次的渲染器
};

class PlaneSyncCallback : public vtkCommand {
public:
	static PlaneSyncCallback* New() { return new PlaneSyncCallback; }

	void Execute(vtkObject* caller, unsigned long eventId, void* callData) override {
		if (eventId == vtkCommand::InteractionEvent ||
			eventId == vtkCommand::EndInteractionEvent ||
			eventId == vtkCommand::WindowLevelEvent) {

			vtkImagePlaneWidget* triggeredPlane = vtkImagePlaneWidget::SafeDownCast(caller);
			if (!triggeredPlane) return;

			// 根据触发的plane widget更新对应的2D视图
			if (triggeredPlane == imagePlaneX) {
				UpdateXView();
			}
			else if (triggeredPlane == imagePlaneY) {
				UpdateYView();
			}
			else if (triggeredPlane == imagePlaneZ) {
				UpdateZView();
			}

			// 更新所有2D窗口
			RenderAll2DWindows();

			// 更新窗口标题显示当前切片位置
			UpdateWindowTitles();
		}
	}

	// 更新X视图
	void UpdateXView() {
		if (!imageActorX || !imagePlaneX) return;

		// 获取当前切片位置
		int sliceIndex = imagePlaneX->GetSliceIndex();

		// 更新图像actor
		imageActorX->GetMapper()->SetInputConnection(imagePlaneX->GetReslice()->GetOutputPort());
		imageActorX->GetMapper()->Update();

		// 可选：记录调试信息
		//std::cout << "X Plane updated - Slice: " << sliceIndex << std::endl;
	}

	// 更新Y视图
	void UpdateYView() {
		if (!imageActorY || !imagePlaneY) return;

		int sliceIndex = imagePlaneY->GetSliceIndex();
		imageActorY->GetMapper()->SetInputConnection(imagePlaneY->GetReslice()->GetOutputPort());
		imageActorY->GetMapper()->Update();

		//std::cout << "Y Plane updated - Slice: " << sliceIndex << std::endl;
	}

	// 更新Z视图
	void UpdateZView() {
		if (!imageActorZ || !imagePlaneZ) return;

		int sliceIndex = imagePlaneZ->GetSliceIndex();
		imageActorZ->GetMapper()->SetInputConnection(imagePlaneZ->GetReslice()->GetOutputPort());
		imageActorZ->GetMapper()->Update();

		//std::cout << "Z Plane updated - Slice: " << sliceIndex << std::endl;
	}

	// 渲染所有2D窗口
	void RenderAll2DWindows() {
		if (renderWindow_X) renderWindow_X->Render();
		if (renderWindow_Y) renderWindow_Y->Render();
		if (renderWindow_Z) renderWindow_Z->Render();
	}

	// 更新窗口标题
	void UpdateWindowTitles() {
		if (renderWindow_X && imagePlaneX) {
			int sliceX = imagePlaneX->GetSliceIndex();
			std::string titleX = "X-Axis View - Slice: " + std::to_string(sliceX);
			renderWindow_X->SetWindowName(titleX.c_str());
		}

		if (renderWindow_Y && imagePlaneY) {
			int sliceY = imagePlaneY->GetSliceIndex();
			std::string titleY = "Y-Axis View - Slice: " + std::to_string(sliceY);
			renderWindow_Y->SetWindowName(titleY.c_str());
		}

		if (renderWindow_Z && imagePlaneZ) {
			int sliceZ = imagePlaneZ->GetSliceIndex();
			std::string titleZ = "Z-Axis View - Slice: " + std::to_string(sliceZ);
			renderWindow_Z->SetWindowName(titleZ.c_str());
		}
	}

	// 公共成员变量
	vtkImagePlaneWidget* imagePlaneX;
	vtkImagePlaneWidget* imagePlaneY;
	vtkImagePlaneWidget* imagePlaneZ;

	vtkImageActor* imageActorX;
	vtkImageActor* imageActorY;
	vtkImageActor* imageActorZ;

	vtkRenderWindow* renderWindow_X;
	vtkRenderWindow* renderWindow_Y;
	vtkRenderWindow* renderWindow_Z;

private:
	// 私有辅助方法
	bool IsValidPointer(void* ptr) {
		return ptr != nullptr;
	}
};


void CMy000MFCDlg::SetupImagePlane(vtkImagePlaneWidget* plane, vtkAlgorithmOutput* input, vtkCellPicker* picker,
	int orientation,const int dimensions[3],double windowLevel[2],double opacity)
{
	plane->SetInputConnection(input);
	plane->SetPicker(picker);

	// 设置平面方向
	switch (orientation) {
	case 0: plane->SetPlaneOrientationToXAxes(); break;
	case 1: plane->SetPlaneOrientationToYAxes(); break;
	case 2: plane->SetPlaneOrientationToZAxes(); break;
	}

	plane->RestrictPlaneToVolumeOn();

	// 边缘设置
	vtkProperty* marginProp = plane->GetMarginProperty();
	marginProp->SetOpacity(0);
	plane->SetMarginSizeX(0);
	plane->SetMarginSizeY(0);

	// 重采样和显示设置
	plane->SetResliceInterpolateToLinear();
	plane->DisplayTextOn();
	plane->SetWindowLevel(windowLevel[0], windowLevel[1]);

	// 设置切片位置（居中）
	plane->SetSliceIndex(dimensions[orientation] / 2);

	// 鼠标交互设置
	plane->SetLeftButtonAction(1);  // 左键：平移切片
	plane->SetMiddleButtonAction(0); // 中键：无操作

	// 平面透明度
	plane->GetTexturePlaneProperty()->SetOpacity(opacity);
}

void CMy000MFCDlg::vtkInit()
{
	reader1 = vtkSmartPointer <vtkDICOMImageReader>::New();
	reader = vtkSmartPointer<vtkImageFlip>::New();

	//创建三视图
	imagePlaneX = vtkSmartPointer<vtkImagePlaneWidget>::New();
	imagePlaneY = vtkSmartPointer<vtkImagePlaneWidget>::New();
	imagePlaneZ = vtkSmartPointer<vtkImagePlaneWidget>::New();
	//创建拾取
	picker = vtkSmartPointer<vtkCellPicker>::New();
	//创建四视图渲染器、窗口
	renderer_3D = vtkSmartPointer<vtkRenderer>::New();
	renderer_x = vtkSmartPointer<vtkRenderer>::New();
	renderer_y = vtkSmartPointer<vtkRenderer>::New();
	renderer_z = vtkSmartPointer<vtkRenderer>::New();
	renderWindow_3D = vtkSmartPointer<vtkRenderWindow>::New();
	renderWindow_x = vtkSmartPointer<vtkRenderWindow>::New();
	renderWindow_y = vtkSmartPointer<vtkRenderWindow>::New();
	renderWindow_z = vtkSmartPointer<vtkRenderWindow>::New();
	//创建体渲染
	volumeMapper = vtkSmartPointer<vtkGPUVolumeRayCastMapper>::New();
	volume = vtkSmartPointer<vtkVolume>::New();
	//创建交互器
	renderWindowInteractor_3D = vtkSmartPointer< vtkRenderWindowInteractor>::New();
	renderWindowInteractor_x = vtkSmartPointer< vtkRenderWindowInteractor>::New();
	renderWindowInteractor_y = vtkSmartPointer< vtkRenderWindowInteractor>::New();
	renderWindowInteractor_z = vtkSmartPointer< vtkRenderWindowInteractor>::New();
	//创建交互器样式
	style_3D = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
	style_x = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
	style_y = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
	style_z = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
	//创建渲染器
	rendererx = vtkSmartPointer<vtkRenderer>::New();
	renderery = vtkSmartPointer<vtkRenderer>::New();
	rendererz = vtkSmartPointer<vtkRenderer>::New();
	//创建演员
	ImageActorX = vtkSmartPointer<vtkImageActor>::New();
	ImageActorY = vtkSmartPointer<vtkImageActor>::New();
	ImageActorZ = vtkSmartPointer<vtkImageActor>::New();
	//创建窗宽窗位
	windowLevelx = vtkSmartPointer<vtkImageMapToWindowLevelColors>::New();
	windowLevely = vtkSmartPointer<vtkImageMapToWindowLevelColors>::New();
	windowLevelz = vtkSmartPointer<vtkImageMapToWindowLevelColors>::New();
	//创建方向widget
	orientationWidget = vtkSmartPointer<vtkOrientationMarkerWidget>::New();
	iconActor = vtkSmartPointer <vtkAxesActor>::New();
	//创建slider
	sliderX = vtkSmartPointer<vtkSliderWidget>::New();
	sliderRepX = vtkSmartPointer<vtkSliderRepresentation2D>::New();
}

vtkSmartPointer<vtkVolumeProperty> CMy000MFCDlg::SetVolumeProperty()
{
	vtkSmartPointer<vtkVolumeProperty> volumeProperty = vtkSmartPointer<vtkVolumeProperty>::New();
	volumeProperty->SetInterpolationTypeToLinear();
	volumeProperty->ShadeOn(); 
	volumeProperty->SetAmbient(0.4);
	volumeProperty->SetDiffuse(0.6);
	volumeProperty->SetSpecular(0.2);

	vtkSmartPointer<vtkPiecewiseFunction> compositeOpacity = vtkSmartPointer<vtkPiecewiseFunction>::New();
	compositeOpacity->AddPoint(70, 0.00);
	compositeOpacity->AddPoint(90, 0.40);
	compositeOpacity->AddPoint(180, 0.60);
	volumeProperty->SetScalarOpacity(compositeOpacity); //设置不透明度传输函数

	vtkSmartPointer<vtkPiecewiseFunction> volumeGradientOpacity = vtkSmartPointer<vtkPiecewiseFunction>::New();
	volumeGradientOpacity->AddPoint(10, 0.0);
	volumeGradientOpacity->AddPoint(90, 0.5);
	volumeGradientOpacity->AddPoint(100, 1.0);
	volumeProperty->SetGradientOpacity(volumeGradientOpacity);//设置梯度不透明度效果对比

	vtkSmartPointer<vtkColorTransferFunction> color = vtkSmartPointer<vtkColorTransferFunction>::New();
	color->AddRGBPoint(0.000, 0.00, 0.00, 0.00);
	color->AddRGBPoint(64.00, 1.00, 0.52, 0.30);
	color->AddRGBPoint(190.0, 1.00, 1.00, 1.00);
	color->AddRGBPoint(220.0, 0.20, 0.20, 0.20);
	volumeProperty->SetColor(color);
	return volumeProperty;
}

class ControlMouseCallback : public vtkCommand {
public:
	static ControlMouseCallback* New() { return new ControlMouseCallback; }

	void Execute(vtkObject* caller, unsigned long eventId, void* callData) override {
		if (eventId == vtkCommand::MouseMoveEvent) {
			vtkRenderWindowInteractor* interactor = static_cast<vtkRenderWindowInteractor*>(caller);

			// 获取鼠标在屏幕上的位置
			int* pos = interactor->GetEventPosition();

			// 获取控件窗口的位置和大小
			RECT controlRect;
			GetWindowRect(controlHwnd, &controlRect);

			// 检查鼠标是否在控件区域内
			POINT mousePoint = { pos[0], pos[1] };
			BOOL isInControl = PtInRect(&controlRect, mousePoint);

			// 检查状态变化
			if (wasInControl && !isInControl) {
				// 鼠标离开控件
				wasInControl = FALSE;
				
				ShowImagePlanes();
			}
			else if (!wasInControl && isInControl) {
				// 鼠标进入控件
				wasInControl = TRUE;
			
				HideImagePlanes();
			}

			// 更新渲染
			if (renderWindow) {
				renderWindow->Render();
			}
		}
	}

	// 显示图像平面
	void ShowImagePlanes() {
		if (imagePlaneX) {
			imagePlaneX->On();
			imagePlaneX->GetTexturePlaneProperty()->SetOpacity(0.2);
		}
		if (imagePlaneY) {
			imagePlaneY->On();
			imagePlaneY->GetTexturePlaneProperty()->SetOpacity(0.2);
		}
		if (imagePlaneZ) {
			imagePlaneZ->On();
			imagePlaneZ->GetTexturePlaneProperty()->SetOpacity(0.2);
		}
	}

	// 隐藏图像平面
	void HideImagePlanes() {
		if (imagePlaneX) imagePlaneX->Off();
		if (imagePlaneY) imagePlaneY->Off();
		if (imagePlaneZ) imagePlaneZ->Off();
	}

	// 公共成员变量
	vtkImagePlaneWidget* imagePlaneX = nullptr;
	vtkImagePlaneWidget* imagePlaneY = nullptr;
	vtkImagePlaneWidget* imagePlaneZ = nullptr;
	vtkRenderWindow* renderWindow = nullptr;
	HWND controlHwnd = nullptr;  // 控件窗口句柄

private:
	BOOL wasInControl = FALSE;  // 记录上一次鼠标状态
};

void CMy000MFCDlg::SetWindowLevel(vtkSmartPointer<vtkImageMapToWindowLevelColors> windowlevel, vtkSmartPointer<vtkImagePlaneWidget> imageplane)
{
	windowlevel->SetInputConnection(imageplane->GetReslice()->GetOutputPort());
	windowlevel->SetLevel(100);
	windowlevel->SetWindow(200);
}

void CMy000MFCDlg::OnBnClickedVolumerender()
{
	this->vtkInit(); 
	//reader1->SetDirectoryName("3.000000-TRI LIVER C--55249");//dicom序列文件夹位置
	CStringA strA(filePath);          // 转换为ANSI字符串
	const char* pChar = strA;    // 获取const char*指针
	reader1->SetDirectoryName(pChar);
	reader1->Update();
	reader->SetInputData(reader1->GetOutput());
	reader->Update();
	reader->GetOutput()->GetDimensions(dimensions);

	int minSliceX = 0;
	cout << minSliceX << endl;
	int maxSliceX =200;
	cout << maxSliceX << endl;
	sliderRepX->SetMinimumValue(minSliceX);
	sliderRepX->SetMaximumValue(maxSliceX);
	sliderRepX->SetValue(10); // 初始值
	sliderRepX->SetTitleText("X Slice");
	sliderRepX->GetPoint1Coordinate()->SetCoordinateSystemToNormalizedDisplay();
	sliderRepX->GetPoint1Coordinate()->SetValue(0.1, 0.1);
	sliderRepX->GetPoint2Coordinate()->SetCoordinateSystemToNormalizedDisplay();
	sliderRepX->GetPoint2Coordinate()->SetValue(0.9, 0.5);

	sliderX->SetInteractor(renderWindowInteractor_3D);
	sliderX->SetRepresentation(sliderRepX);
	sliderX->SetAnimationModeToAnimate();
	sliderX->EnabledOn();

	//设置planeWidget的属性
	this->SetupImagePlane(imagePlaneX, reader->GetOutputPort(), picker, 0, dimensions, windowLevel);
	this->SetupImagePlane(imagePlaneY, reader->GetOutputPort(), picker, 1, dimensions, windowLevel);
	this->SetupImagePlane(imagePlaneZ, reader->GetOutputPort(), picker, 2, dimensions, windowLevel);
	
	
	volumeMapper->SetInputConnection(reader->GetOutputPort());
	volume->SetMapper(volumeMapper);
	volumeProperty = this->SetVolumeProperty();
	volume->SetProperty(volumeProperty);
	renderer_3D->AddVolume(volume);

	renderWindow_3D->AddRenderer(renderer_3D);
	renderWindow_x->AddRenderer(renderer_x);
	renderWindow_y->AddRenderer(renderer_y);
	renderWindow_z->AddRenderer(renderer_z);

	
	pWnd_3D = GetDlgItem(IDC_PIC4);
	hWnd_3D = pWnd_3D->GetSafeHwnd();
	pWnd_3D->GetClientRect(&rect_3D);
	renderWindow_3D->SetParentId(hWnd_3D);
	renderWindow_3D->SetSize(rect_3D.Width(), rect_3D.Height());


	pWnd_x = GetDlgItem(IDC_PIC1);
	hWnd_x = pWnd_x->GetSafeHwnd();
	pWnd_x->GetClientRect(&rect_x);
	renderWindow_x->SetParentId(hWnd_x);
	renderWindow_x->SetSize(rect_x.Width(), rect_x.Height());

	pWnd_y = GetDlgItem(IDC_PIC2);
	hWnd_y = pWnd_y->GetSafeHwnd();
	pWnd_y->GetClientRect(&rect_y);
	renderWindow_y->SetParentId(hWnd_y);
	renderWindow_y->SetSize(rect_y.Width(), rect_y.Height());

	pWnd_z = GetDlgItem(IDC_PIC3);
	hWnd_z = pWnd_z->GetSafeHwnd();
	pWnd_z->GetClientRect(&rect_z);
	renderWindow_z->SetParentId(hWnd_z);
	renderWindow_z->SetSize(rect_z.Width(), rect_z.Height());



	renderWindowInteractor_3D->SetRenderWindow(renderWindow_3D);
	renderWindowInteractor_x->SetRenderWindow(renderWindow_x);
	renderWindowInteractor_y->SetRenderWindow(renderWindow_y);
	renderWindowInteractor_z->SetRenderWindow(renderWindow_z);
	
	renderWindowInteractor_3D->SetInteractorStyle(style_3D);
	renderWindowInteractor_x->SetInteractorStyle(style_x);
	renderWindowInteractor_y->SetInteractorStyle(style_y);
	renderWindowInteractor_z->SetInteractorStyle(style_z);

	orientationWidget->SetOutlineColor(0.9300, 0.5700, 0.1300);//设置rgb颜色
	orientationWidget->SetOrientationMarker(iconActor);
	orientationWidget->SetInteractor(renderWindowInteractor_3D);
	orientationWidget->SetViewport(0.0, 0.0, 0.2, 0.2);
	orientationWidget->SetEnabled(1);
	orientationWidget->InteractiveOn();

	imagePlaneX->SetDefaultRenderer(renderer_3D);
	imagePlaneY->SetDefaultRenderer(renderer_3D);
	imagePlaneZ->SetDefaultRenderer(renderer_3D);

	this->SetWindowLevel(windowLevelx, imagePlaneX);
	this->SetWindowLevel(windowLevely, imagePlaneY);
	this->SetWindowLevel(windowLevelz, imagePlaneZ);

	ImageActorX->GetMapper()->SetInputConnection(windowLevelx->GetOutputPort());
	ImageActorY->GetMapper()->SetInputConnection(windowLevely->GetOutputPort());
	ImageActorZ->GetMapper()->SetInputConnection(windowLevelz->GetOutputPort());

	rendererx->AddActor(ImageActorX);
	renderery->AddActor(ImageActorY);
	rendererz->AddActor(ImageActorZ);


	renderer_3D->SetBackground(1.0, 1.0, 1.0);
	rendererx->SetBackground(1.0, 1.0, 1.0);
	renderery->SetBackground(1.0, 1.0, 1.0);
	rendererz->SetBackground(1.0, 1.0, 1.0);

	

	renderWindow_x->AddRenderer(rendererx);
	renderWindow_y->AddRenderer(renderery);
	renderWindow_z->AddRenderer(rendererz);
	renderWindow_3D->AddRenderer(renderer_3D);

	

	imagePlaneX->SetInteractor(renderWindowInteractor_3D);
	imagePlaneY->SetInteractor(renderWindowInteractor_3D);
	imagePlaneZ->SetInteractor(renderWindowInteractor_3D);

	/*auto mouseCallback = vtkSmartPointer<MouseEnterCallback>::New();
	mouseCallback->imagePlaneX = imagePlaneX;
	mouseCallback->imagePlaneY = imagePlaneY;
	mouseCallback->imagePlaneZ = imagePlaneZ;

	mouseCallback->renderer_ = renderer_3D;

	mouseCallback->renderWindow = renderWindow_3D;

	renderWindowInteractor_3D->AddObserver(vtkCommand::MouseMoveEvent, mouseCallback);*/

	renderWindowInteractor_3D->Initialize();
	renderWindowInteractor_x->Initialize();
	renderWindowInteractor_y->Initialize();
	renderWindowInteractor_z->Initialize();

	imagePlaneX->On();
	imagePlaneY->On();
	imagePlaneZ->On();

	renderer_3D->ResetCamera();
	renderer_x->ResetCamera();
	renderer_y->ResetCamera();
	renderer_z->ResetCamera();

	renderWindow_3D->Render();
	renderWindow_x->Render();
	renderWindow_y->Render();
	renderWindow_z->Render();

	auto syncCallback = vtkSmartPointer<PlaneSyncCallback>::New();

	// 设置回调的成员变量
	syncCallback->imagePlaneX = imagePlaneX;
	syncCallback->imagePlaneY = imagePlaneY;
	syncCallback->imagePlaneZ = imagePlaneZ;

	syncCallback->imageActorX = ImageActorX;
	syncCallback->imageActorY = ImageActorY;
	syncCallback->imageActorZ = ImageActorZ;

	syncCallback->renderWindow_X = renderWindow_x;
	syncCallback->renderWindow_Y = renderWindow_y;
	syncCallback->renderWindow_Z = renderWindow_z;

	// 为所有plane widget添加回调
	imagePlaneX->AddObserver(vtkCommand::InteractionEvent, syncCallback);
	imagePlaneX->AddObserver(vtkCommand::EndInteractionEvent, syncCallback);
	imagePlaneX->AddObserver(vtkCommand::WindowLevelEvent, syncCallback);

	imagePlaneY->AddObserver(vtkCommand::InteractionEvent, syncCallback);
	imagePlaneY->AddObserver(vtkCommand::EndInteractionEvent, syncCallback);
	imagePlaneY->AddObserver(vtkCommand::WindowLevelEvent, syncCallback);

	imagePlaneZ->AddObserver(vtkCommand::InteractionEvent, syncCallback);
	imagePlaneZ->AddObserver(vtkCommand::EndInteractionEvent, syncCallback);
	imagePlaneZ->AddObserver(vtkCommand::WindowLevelEvent, syncCallback);


	// 创建回调实例
	//auto mouseCallback = vtkSmartPointer<ControlMouseCallback>::New();

	//// 设置回调参数
	//mouseCallback->imagePlaneX = imagePlaneX;
	//mouseCallback->imagePlaneY = imagePlaneY;
	//mouseCallback->imagePlaneZ = imagePlaneZ;
	//mouseCallback->renderWindow = renderWindow_3D;
	//mouseCallback->controlHwnd = hWnd_x;  // 设置控件窗口句柄

	//// 将回调添加到交互器
	//vtkRenderWindowInteractor* interactor = renderWindow_3D->GetInteractor();
	//if (interactor) {
	//	interactor->AddObserver(vtkCommand::MouseMoveEvent, mouseCallback);
	//}

	renderWindowInteractor_3D->Start();
	renderWindowInteractor_x->Start();
	renderWindowInteractor_y->Start();
	renderWindowInteractor_z->Start();
	
}


void CMy000MFCDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	//if (nIDEvent == 1 && m_bRendering) {
	//	// 处理 VTK 事件（鼠标交互等）
	//	if (interactor) {
	//		interactor->ProcessEvents();
	//	}
	//}
	
	CDialogEx::OnTimer(nIDEvent);
}












