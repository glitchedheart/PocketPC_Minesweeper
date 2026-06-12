// minesweep.cpp : Defines the entry point for the application.
//
#include "stdafx.h"
#include <aygshell.h>

#include "Game.h"

// move these to a string table later
WCHAR szAppName[8]= L"MSWEEP";
WCHAR szTitle[12] = L"MineSweeper";

// forward declarations
BOOL InitApplication (HINSTANCE hInstance);
HWND InitInstance(HINSTANCE hInstance, int nCmdShow);
BOOL showAppIfRunning(WCHAR* appname, WCHAR* winTitle);
LRESULT CALLBACK WndProc(HWND hWnd,UINT message,WPARAM uParam,LPARAM lParam);

CGame *gamePtr;
HINSTANCE hMainInstance;
bool m_lmouseButtonDown;

int WINAPI WinMain(	HINSTANCE hInstance, HINSTANCE hPrevInstance,LPTSTR lpCmdLine, int nCmdShow)
{
	MSG msg;
	HWND wndHandle = NULL;
	HACCEL hAccel = NULL;

	hMainInstance = hInstance;

	// if the app is running already, return 0 and bail.
	if (showAppIfRunning(szAppName, szTitle))
		return 0;

	// if this is the first time this app is run
	// register the class with the system
	if (hPrevInstance == 0) {
		if (InitApplication(hInstance) == FALSE)
			return(FALSE);
    }

	// init this instance of the app
    if (InitInstance(hInstance, nCmdShow) == FALSE)
		return(FALSE);

//	hAccel = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDR_ACCELERATOR1));

    while (GetMessage(&msg, NULL, 0, 0) == TRUE) 
	{
		if (!TranslateAccelerator(wndHandle,hAccel, &msg)) 
		{
			TranslateMessage (&msg);
			DispatchMessage(&msg);
		}
    }

	// delete the gamePtr
	if (gamePtr)
		delete gamePtr;

    return(msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hWnd,UINT message,WPARAM uParam,LPARAM lParam)
{
	POINT		Pos;					// holds where the pen clicked
	
	switch (message) 
	{
		case WM_CREATE:			
			// init the game
			gamePtr = new CGame();
			gamePtr->reset();
			m_lmouseButtonDown = false;
			// redraw the screen
			InvalidateRect(hWnd, NULL, TRUE);
		break;

		case WM_PAINT:
			PAINTSTRUCT ps;
			HDC			hdc;

			hdc = BeginPaint(hWnd, &ps);
				
			// only draw if the game has been inited
			if (gamePtr)
				gamePtr->draw(&hdc);

			EndPaint(hWnd, &ps);
	    break;

		case WM_LBUTTONDOWN:
			if (!gamePtr->isGameOver())
			{
				SHRGINFO    shrg;

				shrg.cbSize = sizeof(shrg);
				shrg.hwndClient = hWnd;
				shrg.ptDown.x = LOWORD(lParam);
				shrg.ptDown.y = HIWORD(lParam);
				shrg.dwFlags = SHRG_RETURNCMD ;

				POINTSTOPOINT(Pos, lParam);
				Pos.y -= 26;
				
				// check for a click hold
				if (SHRecognizeGesture(&shrg) == GN_CONTEXTMENU) 
				{
					SetCapture(hWnd);
					m_lmouseButtonDown = true;	
					gamePtr->LMouseButton(Pos, m_lmouseButtonDown, false);
				}
				// check for a normal click
				else
					gamePtr->RMouseButton(Pos);

				// redraw after a click
				InvalidateRect(hWnd, NULL, TRUE);
			}
		break;

		case WM_LBUTTONUP:
			if (!gamePtr->isGameOver())
			{
				// only handle this if the leftMouse is down
				if (m_lmouseButtonDown)
				{
					// let the mouse go
					ReleaseCapture();
					m_lmouseButtonDown = false;

					POINTSTOPOINT(Pos, lParam);
					Pos.y -= 26;

					// let the game handle the mouse event now
					gamePtr->LMouseButton(Pos, m_lmouseButtonDown, false);

					// force a redraw here	
					InvalidateRect(hWnd, NULL, TRUE);

					// check if the game is over
					int rc = gamePtr->checkWin();
					// show the end game dialog
					if (rc == 1)
					{
						MessageBox(hWnd, L"You Won!", L"MineSweeper", MB_OK);
						gamePtr->reset();
						InvalidateRect(hWnd, NULL, TRUE);
					}
					else if (rc == -1)
					{
						MessageBox(hWnd, L"You Lost!", L"MineSweeper", MB_OK);
						gamePtr->reset();
						InvalidateRect(hWnd, NULL, TRUE);
					}
				}
			}
		break;

		case WM_CLOSE:
			DestroyWindow(hWnd);
		break;

		case WM_DESTROY:
			PostQuitMessage(0);
		break;

		default:
			return (DefWindowProc(hWnd, message, uParam, lParam));
    }

    return (0);

}

/*************************************************************
* showAppIfRunning
* Moves the app to the foreground if it is currently running
*************************************************************/
BOOL showAppIfRunning(WCHAR* appname, WCHAR* winTitle)
{
	HWND wndHandle;

	wndHandle = FindWindow(szAppName, szTitle);	
	if (wndHandle) 
	{
		SetForegroundWindow (wndHandle);    
		return TRUE;
	}
	return FALSE;
}

/*************************************************************
* InitApplication
* Runs once
*************************************************************/
BOOL InitApplication (HINSTANCE hInstance)
{
    WNDCLASSW wc;

    wc.style = 0 ;
    wc.lpfnWndProc = (WNDPROC) WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = NULL;
    wc.hCursor = NULL;
    wc.hbrBackground = (HBRUSH) GetStockObject(WHITE_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = szAppName;

    return RegisterClass(&wc);
}

HWND InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	HWND hWnd;
	
    // Use the default window settings.
	hWnd = CreateWindow(szAppName,szTitle,WS_VISIBLE,
	                     0,0,CW_USEDEFAULT,CW_USEDEFAULT,
	                     NULL, NULL, hInstance, NULL);


     if (hWnd == 0)    // Check whether values returned by CreateWindow() are valid.
		return (FALSE);
	 if (IsWindow(hWnd) != TRUE)
	    return (FALSE);

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

   return(hWnd);                  // Window handle hWnd is valid.
}