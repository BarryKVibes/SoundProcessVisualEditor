extern	BitMap offscreen;
				default:
					MakeOffScreenBitMap (BLANK);
				break;
					
			}/*end switch FuncOn*/
}/*END REDRAW OFFSCREEN*/
Make_Func_Pict()
{
	GrafPtr	thePort;
	
	GetPort(&thePort);
	
	PreviousFuncPictRect=FuncPictRect;
	OffsetRect(&PreviousFuncPictRect,mouseLoc.h+FuncPictRect.left,mouseLoc.v+FuncPictRect.top);
			if(ButtonPressed){
				InsetRect(&PreviousFuncPictRect,10,10);
				EraseRect(&PreviousFuncPictRect);
				ClipRect(&PreviousFuncPictRect);
				InsetRect(&PreviousFuncPictRect,-10,-10);
				Erase_Old_Pict();
				ClipRect(&thePort->portRect);
				}
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&FuncPictRect,&PreviousFuncPictRect,srcXor,nil);
}

Erase_Old_Pict()
{
	GrafPtr	thePort;
	BitMap		srcBits,dstBits;
	
	GetPort(&thePort);
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&FuncPictRect,&PreviousFuncPictRect,srcXor,nil);
}




GrafPtr NewOffPort (r)
Rect	r;
{
GrafPtr	thePort, tmpPort;
BitMap	*theMap;
long	bitCount;
int		rowBytes;
Ptr		bits;

	rowBytes = ((r.right-r.left + 15) / 8) & (~1);
	bitCount = rowBytes * (r.bottom - r.top);
	bits = NewPtr (bitCount);
	if (bits)
	{
		thePort = (GrafPtr) NewPtr ((long) sizeof (GrafPort));
		if (thePort)
		{
			theMap = (BitMap *) NewPtr ((long) sizeof (BitMap));
			if (theMap)
			{
				theMap->bounds = r;
				theMap->rowBytes = rowBytes;
				theMap->baseAddr = bits;
				GetPort	(&tmpPort);
				OpenPort (thePort);
				SetPortBits (theMap);
				PortSize (r.right - r.left, r.bottom - r.top);
				RectRgn (thePort->visRgn, &thePort->portRect);
				ClipRect (&thePort->portRect);
				EraseRect (&thePort->portRect);
				SetPort	(tmpPort);
				return (thePort);
			}
			DisposPtr (thePort);
		}
		DisposPtr (bits);
	}
	return (nil);
}

MakeOffScreenBitMap (Pictnum)
int		Pictnum;
{
GrafPtr			CurrentPort;
extern			GrafPtr			myOffPort;
PicHandle		pic;
Rect				picRect;
extern	Rect	FuncPictRect;

	GetPort(&CurrentPort);
	pic = (PicHandle) GetResource ('PICT', Pictnum);
	FuncPictRect	= (**pic).picFrame;
	OffsetRect (&FuncPictRect, -FuncPictRect.left, -FuncPictRect.top);	/* to (0, 0) */
	myOffPort = NewOffPort (FuncPictRect);	/* draw fish into offscreen port */
	SetPort	(myOffPort);
	/*DrawPicture(pic, &picRect);*/
	DrawPicture(pic, &FuncPictRect);
	ReleaseResource	(pic);
	SetPort	(CurrentPort);
	/*DisposeOffPort (myOffPort);*/			/* throw away offscreen port */
}

DisposeOffPort (thePort)
GrafPtr	thePort;
{
	ClosePort (thePort);
	DisposPtr (thePort->portBits.baseAddr);
	DisposPtr (&thePort->portBits);
	DisposPtr (thePort);
}
