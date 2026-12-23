#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "Legacy/LegacyExe.h"

namespace
{
	ICvEngineUtility4* s_pExe = NULL;
	ICvUserInterface2* s_pExeUI = NULL;
}

namespace Legacy
{
	ICvEngineUtility4* exe() { return s_pExe; }
	void setExe(ICvEngineUtility4* pExe) { s_pExe = pExe; }
	ICvUserInterface2* exeUI() { return s_pExeUI; }
	void setExeUI(ICvUserInterface2* pUI) { s_pExeUI = pUI; }
}
