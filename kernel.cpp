extern "C" void clear()
{
    volatile char* vm = (volatile char*) 0xB8000;
    for (int i = 0;i < 80 * 25;i ++)
    {
        vm[i * 2] = ' ';
        vm[i * 2 + 1] = 0x07;
    }
}
extern "C" void print(const char* str , int color)
{
    volatile char* vm = (volatile char*) 0xB8000;
    static int x = 0;
    static int y = 0;
    for (int i = 0;str[i] != '\0';i ++)
    {
        int offset = (y * 80 + x) * 2;
        if (str[i] == '\n')
	{      
            x = 0;
            y++;
            continue;
        }
        if (str[i] == '\b') 
        {
	    if (x > 0) 
	    {
		x --;
		vm[offset] = ' ';
		vm[offset + 1] = color;
	    }
	    continue;
	}
        vm[offset] = str[i];
        vm[offset + 1] = color;
        x ++;
        if(x >= 80)
	{
            x = 0;
            y ++;
        }
        if(y >= 25)
	{
            y = 0;
            clear();
        }
    }
}
extern "C" unsigned char getKey(bool type = 0)
{
    unsigned char key = 0;
    __asm__ __volatile__("inb $0x60, %0" : "=a"(key));
    if(type) return key; 
    if (key & 0x80) return 0;
    switch(key)
    {
	case 0x02: return '1';
	case 0x03: return '2';
	case 0x04: return '3';
	case 0x05: return '4';
	case 0x06: return '5';
	case 0x07: return '6';
	case 0x08: return '7';
	case 0x09: return '8';
	case 0x0A: return '9';
	case 0x0B: return '0';
	case 0x1E: return 'A';
	case 0x30: return 'B';
	case 0x2E: return 'C';
	case 0x20: return 'D';
	case 0x12: return 'E';
	case 0x21: return 'F';
	case 0x22: return 'G';
	case 0x23: return 'H';
	case 0x17: return 'I';
	case 0x24: return 'J';
	case 0x25: return 'K';
	case 0x26: return 'L';
	case 0x32: return 'M';
	case 0x31: return 'N';
	case 0x18: return 'O';
	case 0x19: return 'P';
	case 0x10: return 'Q';
	case 0x13: return 'R';
	case 0x1F: return 'S';
	case 0x14: return 'T';
	case 0x16: return 'U';
	case 0x2F: return 'V';
	case 0x11: return 'W';
	case 0x2D: return 'X';
	case 0x15: return 'Y';
	case 0x2C: return 'Z';
	case 0x39: return ' ';
	case 0x0C: return '-';
	case 0x0D: return '=';
	case 0x0E: return '\b';
	case 0x1A: return '[';
	case 0x1B: return ']';
	case 0x27: return ';';
	case 0x28: return '\'';
	case 0x29: return '`';
	case 0x2B: return '\\';
	case 0x33: return ',';
	case 0x34: return '.';
	case 0x35: return '/';
	case 0x1C: return '\n';
	default: return 0;
    }
}
extern "C" void kmain()
{
    print("Hi!PoopOS\nCopyright (c) 2026 WKf-0000\n" , 0x07);
    char last = 0;
    bool isFirst = 1;
    while(1)
    {
    	char c = getKey();
    	if(c == 0 || c == last) continue;
    	if(c == '\n')
    	{
    	    isFirst = 1;
    	}
    	if(c == ' ') isFirst = 0;
    	int color = 0x07;
    	if(isFirst)
    	{
    	    color = 0x0E;
    	}
    	char str[2] = {c , '\0'};
    	last = c;
    	print(str , color);
    }
}
