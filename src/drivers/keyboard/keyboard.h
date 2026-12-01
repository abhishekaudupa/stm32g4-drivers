#ifndef __KEYBOARD_H__
#define __KEYBOARD_H__

#include <utils/utils.h>
#include <stdlib/io.h>

#define F1      {27, 79, 80}
#define F2      {27, 79, 81}
#define F3      {27, 79, 82}
#define F4      {27, 79, 83}
#define F5      {27, 91, 49, 53, 126}
#define F6      {27, 91, 49, 55, 126}
#define F7      {27, 91, 49, 56, 126}
#define F8      {27, 91, 49, 57, 126}
#define F9      {27, 91, 49, 48, 126}
#define F12     {27, 91, 49, 52, 126}
#define insert  {27, 91, 50, 126}
#define delete  {27, 91, 51, 126}
#define pgup    {27, 91, 53, 126}
#define pgdown  {27, 91, 54, 126}
#define end     {27, 91, 70}
#define home    {27, 91, 72}
#define up      {27, 91, 65}
#define down    {27, 91, 66}
#define right   {27, 91, 67}
#define left    {27, 91, 68}
#define TAB     9

int keyboard_in() {
    uint8_t c;
    if(in(&c, 1)) {
        if ((c >= 32 && c <= 126) 
                || (c == '\r')
                || (c == 0x7f))
            return c;
    }
    return -1;
}

#endif
