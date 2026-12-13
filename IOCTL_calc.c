#include <windows.h>
#include <stdio.h>
#define DriverName L"\\\\.\\IOCTLcalc"
#define IOCTL_ADDETION CTL_CODE(FILE_DEVICE_UNKNOWN,0x800,METHOD_BUFFERED,FILE_ANY_ACCESS)

typedef struct _INPUT_NUMBERS {
    ULONG Number1;
    ULONG Number2;
} INPUT_NUMBERS, *PINPUT_NUMBERS;

int main(){
    wchar_t output[10] = {0};
    char inbuf[10] = {0};
    char inbuf2[10] = {0};
    INPUT_NUMBERS data = {0};
    printf("please enter number\n");
    scanf("%lu", &data.Number1);
    //printf("inbuffer %s\n",inbuf);
    printf("Please enter number 2\n");
    scanf("%lu", &data.Number2);
    HANDLE hDriver = CreateFileW(DriverName,0,FILE_SHARE_READ | FILE_SHARE_WRITE,NULL,OPEN_EXISTING,0,NULL);
    printf("TWO NUMBERS %d,%d\n",data.Number1,data.Number2);
    if(hDriver == INVALID_HANDLE_VALUE){
        printf("Its over %d\n",GetLastError());
        system("pause");
        return 1;
    }
    DWORD retuned;
    BOOL Result = DeviceIoControl(hDriver,IOCTL_ADDETION,&data,sizeof(data),&output,10,&retuned,(LPOVERLAPPED)NULL);
    if(!Result){
        printf("some errro %d\n",retuned);
    }
    CloseHandle(hDriver);
    printf("well your awnser is %ls\n",output);
    system("pause");
    return 0;
}