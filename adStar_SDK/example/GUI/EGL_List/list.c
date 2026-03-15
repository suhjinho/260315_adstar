#include "adStar.h"

extern BOOL process_touch(BOOL* touchdown,EGL_POINT* pPoint);

static void listbox_cb1(EGL_HANDLE h, int event)
{
	int itemcnt, index;
	const char **itemlist;
	const char *selitem;
	int i;

	if(event == LIST_CHANGED) {
		debugprintf("LIST_CHANGED\r\n");
		// Get all item list
		itemlist = egl_listbox_get_all_itemlist(h, &itemcnt);
		debugprintf("All Item %d\r\n", itemcnt);
		for(i = 0; i < itemcnt; i++)
			debugprintf("Item : [%s]\r\n", itemlist[i]);
		// Get selected item list
		selitem = egl_listbox_get_sel_item(h, &index);
		debugprintf("Selected Item [%d] : [%s]\r\n", index, selitem);
		free(itemlist);
	}
}

static void listbox_cb2(EGL_HANDLE h, int event)
{
	int selcnt;
	const char **selitemlist;
	int i;

	if(event == LIST_CHANGED) {
		debugprintf("LIST_CHANGED\r\n");
		selitemlist = egl_listbox_get_multiple_sel_itemlist(h, &selcnt);
		debugprintf("Selected Items %d \r\n", selcnt);
		for(i = 0; i < selcnt; i++)
			debugprintf("Selected Item : [%s]\r\n", selitemlist[i]);
		free(selitemlist);
	}
}
	
void list_main()
{
	EGL_POINT touch_pt;
	BOOL touchdown=FALSE;
	EGL_HANDLE hWin;
	EGL_HANDLE listbox[2];
	
	egl_init();

	hWin = egl_create_window("Main Window");

	listbox[0] = egl_create_listbox(100, 100, 200, 200, FALSE);
	egl_listbox_set_scrollwidth(listbox[0],40);
	listbox[1] = egl_create_listbox(400, 100, 200, 200, TRUE);
	egl_listbox_set_scrollwidth(listbox[1],40);

	egl_listbox_callback(listbox[0], listbox_cb1);
	egl_listbox_callback(listbox[1], listbox_cb2);

		int i;
	{
		char str_text[16];
		for(i=0;i<100;i++)
		{
			sprintf(str_text,"ListBoxItem %d",i);
			egl_listbox_additem(listbox[0],str_text);
			egl_listbox_additem(listbox[1],str_text);
		}
	}
	// Delete last item
	egl_listbox_delitem(listbox[0]);
	// Delete "ListBoxItem 3" item
	egl_listbox_delitem_text(listbox[1], "ListBoxItem 3");

	// Set background color
	egl_listbox_set_bgcolor(listbox[1], MAKE_COLORREF(0xff, 0xff, 0xff));
	// Set selected background color
	egl_listbox_set_selbgcolor(listbox[1], MAKE_COLORREF(0x66, 0x0, 0x0));
	// Set text color
	egl_listbox_set_textcolor(listbox[1], MAKE_COLORREF(0, 0, 0x66));
	// Set selected text color
	egl_listbox_set_seltextcolor(listbox[1], MAKE_COLORREF(0xff, 0xff, 0xff));
	egl_window_add_object(hWin, listbox[0]);
	egl_window_add_object(hWin, listbox[1]);

	egl_window_show(hWin, TRUE);
	
	egl_draw();

	while(1)
	{
		BOOL bEvent = TRUE;
		
		if(process_touch(&touchdown, &touch_pt))
			egl_user_touch_input(touchdown, &touch_pt);
		else 
			bEvent = FALSE;
		egl_draw();
	}
}
