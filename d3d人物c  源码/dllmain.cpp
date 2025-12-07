// dllmain.cpp : 定义 DLL 应用程序的入口点。
#include <d3d9.h>
//#include <d3dx9.h>
#include <Windows.h>
#include <vector>
#include <process.h>
#include "detours.h"
#pragma comment(lib,"d3d9.lib")
//#pragma comment(lib,"d3dx9.lib")
using namespace std;
typedef HRESULT(WINAPI *oDrawIndexedPrimitive)(LPDIRECT3DDEVICE9 pDevice, D3DPRIMITIVETYPE type, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount);
oDrawIndexedPrimitive DrawIndexedPrimitive_orig;
HRESULT WINAPI MyDrawIndexedPrimitive(LPDIRECT3DDEVICE9 pDevice, D3DPRIMITIVETYPE type,
	INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount)
{
	IDirect3DVertexBuffer9* pStreamData = NULL;
	UINT iOffsetInBytes, Stride;
	if (pDevice->GetStreamSource(0, &pStreamData, &iOffsetInBytes, &Stride) == D3D_OK)
	{
		pStreamData->Release();
	}
	if (Stride >= 31 && Stride <= 49 || Stride >= 59 && Stride <= 73 || Stride == 32 && NumVertices >= 151) {
		pDevice->SetRenderState((D3DRENDERSTATETYPE)23, 5);
		pDevice->SetRenderState((D3DRENDERSTATETYPE)20, 4);
		DrawIndexedPrimitive_orig(pDevice, type, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
		pDevice->SetRenderState((D3DRENDERSTATETYPE)23, 2);
		pDevice->SetRenderState((D3DRENDERSTATETYPE)20, 6);
	
	}
	return DrawIndexedPrimitive_orig(pDevice, type, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
}

void InitHook(LPVOID a)
{
	HWND hWnd = 0;
	while (hWnd == 0)
	{
		hWnd = FindWindowA("CrossFire", "穿越火线");
		Sleep(500);
	}
	IDirect3D9* D3D9 = Direct3DCreate9(D3D_SDK_VERSION);
	D3DPRESENT_PARAMETERS d3dpp = {};
	IDirect3DDevice9* pDevice;
	d3dpp.Windowed = TRUE;
	d3dpp.SwapEffect = D3DSWAPEFFECT_COPY;
	if (D3D9->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd,
		D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d3dpp, &pDevice)!=D3D_OK)
	{
		D3D9->Release();
		return;
	}

	UINT64* Vtable = (UINT64*)pDevice;
	Vtable = (UINT64*)Vtable[0];
	printf("更多资源：www.27cat.com / www.2fzb.biz / www.2fzb.com / www.zzlt0.com\n");
	printf("GameHwnd:%p\n", hWnd);
	printf("pDevice:%p\n", pDevice);
	printf("Vtable:%0llx\n", Vtable[82]);
	DrawIndexedPrimitive_orig = (oDrawIndexedPrimitive)Vtable[82];
	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(LPVOID&)DrawIndexedPrimitive_orig, (BYTE*)MyDrawIndexedPrimitive);
	DetourTransactionCommit();

	//pDrawIndexedPrimitive = (oDrawIndexedPrimitive)DetourFunction((BYTE*)Vtable[82], (BYTE*)MyDrawIndexedPrimitive);
	printf("prawIndexedPrimitive:%p\n", DrawIndexedPrimitive_orig);
	D3D9->Release();
	pDevice->Release();
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
	{
		AllocConsole();
		SetConsoleCtrlHandler(NULL, true);
		FILE* fp;
		freopen_s(&fp, "CONOUT$", "w", stdout);
		SetConsoleTitle(L"DC");
		_beginthread(InitHook, 0, 0);
	}
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

