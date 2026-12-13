#include <windows.h>
#include <stdio.h>
#define DriverName L"\\\\.\\IOCTLcalc"
#define IOCTL_ADDETION CTL_CODE(FILE_DEVICE_UNKNOWN,0x800,METHOD_BUFFERED,FILE_ANY_ACCESS)
#define IOCTL_MULTPLICATION CTL_CODE(FILE_DEVICE_UNKNOWN,0x801,METHOD_BUFFERED,FILE_ANY_ACCESS)
#define IOCTL_SUBTRACTION CTL_CODE(FILE_DEVICE_UNKNOWN,0x802,METHOD_BUFFERED,FILE_ANY_ACCESS)
#define IOCTL_DIVISION CTL_CODE(FILE_DEVICE_UNKNOWN,0x803,METHOD_BUFFERED,FILE_ANY_ACCESS)


typedef struct _INPUT_NUMBERS {
    ULONG Number1;
    ULONG Number2;
} INPUT_NUMBERS, *PINPUT_NUMBERS;

int main(){
    //bla bla bla safe input i dont care la la la la 
    BOOL Result;
    wchar_t output[200] = {0};
    int choice;
    INPUT_NUMBERS data = {0};
    printf("please enter number\n");
    scanf_s("%lu", &data.Number1);
    //printf("inbuffer %s\n",inbuf);
    printf("Please enter number 2\n");
    scanf_s("%lu", &data.Number2);
    printf("What you want big man\n");
    scanf_s("%d", &choice);
    HANDLE hDriver = CreateFileW(DriverName,0,FILE_SHARE_READ | FILE_SHARE_WRITE,NULL,OPEN_EXISTING,0,NULL);
    printf("TWO NUMBERS %d,%d\n",data.Number1,data.Number2);
    if(hDriver == INVALID_HANDLE_VALUE){
        printf("Its over %d\n",GetLastError());
        system("pause");
        return 1;
    }
    DWORD retuned;

    switch(choice){
        case 1:
             Result = DeviceIoControl(hDriver,IOCTL_ADDETION,&data,sizeof(data),&output,200,&retuned,(LPOVERLAPPED)NULL);
             break;
        case 2:
             Result = DeviceIoControl(hDriver,IOCTL_MULTPLICATION,&data,sizeof(data),&output,200,&retuned,(LPOVERLAPPED)NULL);
             break;
        case 3:
            Result = DeviceIoControl(hDriver,IOCTL_SUBTRACTION,&data,sizeof(data),&output,200,&retuned,(LPOVERLAPPED)NULL);
            break;
        case 4:
            Result = DeviceIoControl(hDriver,IOCTL_DIVISION,&data,sizeof(data),&output,200,&retuned,(LPOVERLAPPED)NULL);
            break;
        default:
            printf("i dont speak that bossman");
            break;
    }
    if(!Result){
        printf("some errro %d\n",retuned);
        printf("your error sir %d\n",GetLastError());
    }
    CloseHandle(hDriver);
    printf("well your awnser is %ls\n",output);
    system("pause");
    return 0;
}