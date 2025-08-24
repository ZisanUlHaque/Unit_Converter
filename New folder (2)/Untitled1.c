#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_COMBO_CATEGORY 100
#define ID_COMBO_FROM     101
#define ID_COMBO_TO       102
#define ID_EDIT_INPUT     103
#define ID_BTN_CONVERT    104
#define ID_EDIT_RESULT    105

// ---------- Categories & Units ----------
const char* categories[] = {"Length", "Weight", "Temperature", "Time", "Speed", "Volume", "Area", "Data"};

const char* lengthUnits[] = {"Meter","Kilometer","Centimeter","Millimeter","Inch","Foot"};
const char* weightUnits[] = {"Gram","Kilogram","Pound","Ounce"};
const char* tempUnits[]   = {"Celsius","Fahrenheit","Kelvin"};
const char* timeUnits[]   = {"Second","Minute","Hour","Day"};
const char* speedUnits[]  = {"m/s","km/h","mph","ft/s"};
const char* volumeUnits[] = {"Liter","Milliliter","Cubic Meter","Gallon"};
const char* areaUnits[]   = {"Square Meter","Square Kilometer","Hectare","Acre"};
const char* dataUnits[]   = {"Byte","Kilobyte","Megabyte","Gigabyte"};

// ---------- Conversion Functions ----------
double convertLength(double value, int from, int to){
    double meter;
    switch(from){
        case 0: meter=value; break;
        case 1: meter=value*1000; break;
        case 2: meter=value/100; break;
        case 3: meter=value/1000; break;
        case 4: meter=value*0.0254; break;
        case 5: meter=value*0.3048; break;
        default: meter=value;
    }
    switch(to){
        case 0: return meter;
        case 1: return meter/1000;
        case 2: return meter*100;
        case 3: return meter*1000;
        case 4: return meter/0.0254;
        case 5: return meter/0.3048;
        default: return meter;
    }
}

double convertWeight(double value,int from,int to){
    double gram;
    switch(from){
        case 0: gram=value; break;
        case 1: gram=value*1000; break;
        case 2: gram=value*453.592; break;
        case 3: gram=value*28.3495; break;
        default: gram=value;
    }
    switch(to){
        case 0: return gram;
        case 1: return gram/1000;
        case 2: return gram/453.592;
        case 3: return gram/28.3495;
        default: return gram;
    }
}

double convertTemp(double value,int from,int to){
    double celsius;
    switch(from){
        case 0: celsius=value; break;
        case 1: celsius=(value-32)/1.8; break;
        case 2: celsius=value-273.15; break;
        default: celsius=value;
    }
    switch(to){
        case 0: return celsius;
        case 1: return celsius*1.8+32;
        case 2: return celsius+273.15;
        default: return celsius;
    }
}

double convertTime(double value,int from,int to){
    double sec;
    switch(from){
        case 0: sec=value; break;
        case 1: sec=value*60; break;
        case 2: sec=value*3600; break;
        case 3: sec=value*86400; break;
        default: sec=value;
    }
    switch(to){
        case 0: return sec;
        case 1: return sec/60;
        case 2: return sec/3600;
        case 3: return sec/86400;
        default: return sec;
    }
}

double convertSpeed(double value,int from,int to){
    double mps;
    switch(from){
        case 0: mps=value; break;
        case 1: mps=value/3.6; break;
        case 2: mps=value*0.44704; break;
        case 3: mps=value*0.3048; break;
        default: mps=value;
    }
    switch(to){
        case 0: return mps;
        case 1: return mps*3.6;
        case 2: return mps/0.44704;
        case 3: return mps/0.3048;
        default: return mps;
    }
}

double convertVolume(double value,int from,int to){
    double liter;
    switch(from){
        case 0: liter=value; break;
        case 1: liter=value/1000; break;
        case 2: liter=value*1000; break;
        case 3: liter=value*3.78541; break;
        default: liter=value;
    }
    switch(to){
        case 0: return liter;
        case 1: return liter*1000;
        case 2: return liter/1000;
        case 3: return liter/3.78541;
        default: return liter;
    }
}

double convertArea(double value,int from,int to){
    double sqm;
    switch(from){
        case 0: sqm=value; break;
        case 1: sqm=value*1000000; break;
        case 2: sqm=value*10000; break;
        case 3: sqm=value*4046.86; break;
        default: sqm=value;
    }
    switch(to){
        case 0: return sqm;
        case 1: return sqm/1000000;
        case 2: return sqm/10000;
        case 3: return sqm/4046.86;
        default: return sqm;
    }
}

double convertData(double value,int from,int to){
    double byte;
    switch(from){
        case 0: byte=value; break;
        case 1: byte=value*1024; break;
        case 2: byte=value*1024*1024; break;
        case 3: byte=value*1024*1024*1024; break;
        default: byte=value;
    }
    switch(to){
        case 0: return byte;
        case 1: return byte/1024;
        case 2: return byte/(1024*1024);
        case 3: return byte/(1024*1024*1024);
        default: return byte;
    }
}

// ---------- Window Procedure ----------
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam){
    static HWND hComboCategory, hComboFrom, hComboTo, hInput, hResult, hButton;

    switch(msg){
        case WM_CREATE:
            // Category
            CreateWindow("STATIC","Category:",WS_VISIBLE|WS_CHILD,20,20,70,20,hwnd,NULL,NULL,NULL);
            hComboCategory=CreateWindow("COMBOBOX",NULL,CBS_DROPDOWNLIST|WS_CHILD|WS_VISIBLE,
                                        100,20,150,200,hwnd,(HMENU)ID_COMBO_CATEGORY,NULL,NULL);
            for(int i=0;i<8;i++)
                SendMessage(hComboCategory,CB_ADDSTRING,0,(LPARAM)categories[i]);
            SendMessage(hComboCategory,CB_SETCURSEL,0,0);

            // From/To
            CreateWindow("STATIC","From:",WS_VISIBLE|WS_CHILD,20,60,60,20,hwnd,NULL,NULL,NULL);
            CreateWindow("STATIC","To:",WS_VISIBLE|WS_CHILD,220,60,60,20,hwnd,NULL,NULL,NULL);

            hComboFrom=CreateWindow("COMBOBOX",NULL,CBS_DROPDOWNLIST|WS_CHILD|WS_VISIBLE,
                                    70,60,120,200,hwnd,(HMENU)ID_COMBO_FROM,NULL,NULL);
            hComboTo=CreateWindow("COMBOBOX",NULL,CBS_DROPDOWNLIST|WS_CHILD|WS_VISIBLE,
                                  270,60,120,200,hwnd,(HMENU)ID_COMBO_TO,NULL,NULL);

            // Fill initial units (Length)
            for(int i=0;i<6;i++){
                SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)lengthUnits[i]);
                SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)lengthUnits[i]);
            }
            SendMessage(hComboFrom,CB_SETCURSEL,0,0);
            SendMessage(hComboTo,CB_SETCURSEL,1,0);

            // Input label + box
            CreateWindow("STATIC","Input:",WS_VISIBLE|WS_CHILD,20,100,50,20,hwnd,NULL,NULL,NULL);
            hInput=CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER,
                                70,100,120,25,hwnd,(HMENU)ID_EDIT_INPUT,NULL,NULL);

            // Convert button
            hButton=CreateWindow("BUTTON","Convert",WS_CHILD|WS_VISIBLE,
                                 220,100,100,25,hwnd,(HMENU)ID_BTN_CONVERT,NULL,NULL);

            // Result label + box (multiline)
            CreateWindow("STATIC","Result:",WS_VISIBLE|WS_CHILD,20,140,50,20,hwnd,NULL,NULL,NULL);
            hResult=CreateWindow("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_READONLY|ES_MULTILINE|WS_VSCROLL,
                                 70,140,300,100,hwnd,(HMENU)ID_EDIT_RESULT,NULL,NULL);
            break;

        case WM_COMMAND:
            if(HIWORD(wParam)==CBN_SELCHANGE && LOWORD(wParam)==ID_COMBO_CATEGORY){
                int cat=SendMessage(hComboCategory,CB_GETCURSEL,0,0);
                SendMessage(hComboFrom,CB_RESETCONTENT,0,0);
                SendMessage(hComboTo,CB_RESETCONTENT,0,0);

                switch(cat){
                    case 0: for(int i=0;i<6;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)lengthUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)lengthUnits[i]);} break;
                    case 1: for(int i=0;i<4;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)weightUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)weightUnits[i]);} break;
                    case 2: for(int i=0;i<3;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)tempUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)tempUnits[i]);} break;
                    case 3: for(int i=0;i<4;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)timeUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)timeUnits[i]);} break;
                    case 4: for(int i=0;i<4;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)speedUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)speedUnits[i]);} break;
                    case 5: for(int i=0;i<4;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)volumeUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)volumeUnits[i]);} break;
                    case 6: for(int i=0;i<4;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)areaUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)areaUnits[i]);} break;
                    case 7: for(int i=0;i<4;i++){SendMessage(hComboFrom,CB_ADDSTRING,0,(LPARAM)dataUnits[i]);
                                                   SendMessage(hComboTo,CB_ADDSTRING,0,(LPARAM)dataUnits[i]);} break;
                }
                SendMessage(hComboFrom,CB_SETCURSEL,0,0);
                SendMessage(hComboTo,CB_SETCURSEL,1,0);
            }

            if(LOWORD(wParam)==ID_BTN_CONVERT){
                char buffer[100], prevText[2048] = "";
                double value,result;
                int fromUnit=SendMessage(hComboFrom,CB_GETCURSEL,0,0);
                int toUnit=SendMessage(hComboTo,CB_GETCURSEL,0,0);
                int cat=SendMessage(hComboCategory,CB_GETCURSEL,0,0);

                GetWindowText(hInput,buffer,100);
                value=atof(buffer);

                switch(cat){
                    case 0: result=convertLength(value,fromUnit,toUnit); break;
                    case 1: result=convertWeight(value,fromUnit,toUnit); break;
                    case 2: result=convertTemp(value,fromUnit,toUnit); break;
                    case 3: result=convertTime(value,fromUnit,toUnit); break;
                    case 4: result=convertSpeed(value,fromUnit,toUnit); break;
                    case 5: result=convertVolume(value,fromUnit,toUnit); break;
                    case 6: result=convertArea(value,fromUnit,toUnit); break;
                    case 7: result=convertData(value,fromUnit,toUnit); break;
                    default: result=value;
                }

                char fromUnitStr[50], toUnitStr[50], line[200];
                SendMessage(hComboFrom, CB_GETLBTEXT, fromUnit, (LPARAM)fromUnitStr);
                SendMessage(hComboTo, CB_GETLBTEXT, toUnit, (LPARAM)toUnitStr);

                sprintf(line, "%.4lf %s -> %.4lf %s\r\n", value, fromUnitStr, result, toUnitStr);

                GetWindowText(hResult, prevText, 2048);
                strcat(prevText, line);
                SetWindowText(hResult, prevText);
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd,msg,wParam,lParam);
    }
    return 0;
}

// ---------- WinMain ----------
int WINAPI WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine,int nCmdShow){
    WNDCLASS wc={0};
    wc.lpfnWndProc=WndProc;
    wc.hInstance=hInstance;
    wc.lpszClassName="UnitConverterClass";
    wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);

    RegisterClass(&wc);

    HWND hwnd=CreateWindow("UnitConverterClass","All-in-One Converter",
                           WS_OVERLAPPEDWINDOW|WS_VISIBLE,
                           100,100,450,300,
                           NULL,NULL,hInstance,NULL);

    MSG msg={0};
    while(GetMessage(&msg,NULL,0,0)){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
