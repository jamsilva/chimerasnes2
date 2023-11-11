#ifndef	_DDLGTMPL_HEADER_
#define _DDLGTMPL_HEADER_

////////////////////////////////////////////////////////////////////////////////
//
//	CODE SAMPLES [Gregory Toprover, (C) 1992-2001]
//
//------------------------------------------------------------------------------
//
//	DYNAMIC DIALOG SAMPLE TEST APPLICATION
//
//------------------------------------------------------------------------------
//
//	DDLGTMPL.H: Dynamic dialog template definitions
//
//==============================================================================

////////////////////////////////////////////////////////////////////////////////
//
//------------------------------------------------------------------------------
//
DWORD FillDlgTemplate			// returns the required buffer size in WORDS
(
	WORD*		pwBuffer,		// buffer to be filled out (NULL to find out the size)
	DWORD		dwStyle,		// dialog window style flags (WS_... and DS_...)
	DWORD		dwExStyle,	// dialog window extended style flags (WS_EX_... )
	UINT		nControls,	// number of controls
	RECT		rcRect,			// size/position in dialog units
	UINT		nFontSize,	// font base size
	WCHAR*	wszFontFace,// font name (UNICODE)
	WCHAR*	wszCaption	// caption text (UNICODE)
);
//
//------------------------------------------------------------------------------
//
DWORD FillDlgItemTemplate	// returns the required buffer size in WORDS
(
	WORD*		pwBuffer,		// buffer to be filled out (NULL to find out the size)
	WCHAR*	wszClass,		// class ordinal (see below) or name text (UNICODE)
											//	0x0080 - Button 
											//	0x0081 - Edit 
											//	0x0082 - Static 
											//	0x0083 - List box 
											//	0x0084 - Scroll bar 
											//	0x0085 - Combo box 
	DWORD		dwStyle,		// dialog window style flags (WS_... and class-specific)
	DWORD		dwExStyle,	// control window extended style flags (WS_EX_... )
	RECT		rcRect,			// size/position in dialog units
	UINT		nCtlID,			// control ID
	WCHAR*	wszTitle		// caption text (UNICODE)
);
//
//==============================================================================


#endif // _DDLGTMPL_HEADER_

