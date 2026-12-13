#include <ntddk.h>
#include <wdf.h>
#define IOCTL_ADDETION CTL_CODE(FILE_DEVICE_UNKNOWN,0x800,METHOD_BUFFERED,FILE_ANY_ACCESS)
#define IOCTL_MULTPLICATION CTL_CODE(FILE_DEVICE_UNKNOWN,0x801,METHOD_BUFFERED,FILE_ANY_ACCESS)
#define IOCTL_SUBTRACTION CTL_CODE(FILE_DEVICE_UNKNOWN,0x802,METHOD_BUFFERED,FILE_ANY_ACCESS)
#define IOCTL_DIVISION CTL_CODE(FILE_DEVICE_UNKNOWN,0x803,METHOD_BUFFERED,FILE_ANY_ACCESS)

typedef struct _INPUT_NUMBERS {
	ULONG Number1;
	ULONG Number2;
} INPUT_NUMBERS, * PINPUT_NUMBERS;

VOID DriverUnload(_In_ PDRIVER_OBJECT DriverOject) {
	UNREFERENCED_PARAMETER(DriverOject);
	UNICODE_STRING symlink = RTL_CONSTANT_STRING(L"\\??\\IOCTLcalc");
	IoDeleteSymbolicLink(&symlink);
	IoDeleteDevice(DriverOject->DeviceObject);
	KdPrint(("Goodbye everyone\n"));
}

NTSTATUS NTAPI KernelCreate(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp) {
	UNREFERENCED_PARAMETER(DeviceObject);
	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	KdPrint(("Kernel Create"));
	return STATUS_SUCCESS;
}

NTSTATUS KernelFunction(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp) {
	UNREFERENCED_PARAMETER(DeviceObject);
	PIO_STACK_LOCATION  stack = IoGetCurrentIrpStackLocation(Irp);
	NTSTATUS status = {0};
	ULONG sum;
	PINPUT_NUMBERS Pnumbers;
	WCHAR buffer[32];
	UNICODE_STRING sumchar;
	PINPUT_NUMBERS Pnumbers;
	PVOID outbuf;
	sumchar.Buffer = buffer;
	sumchar.MaximumLength = sizeof(buffer);
	sumchar.Length = 0;
	switch (stack->Parameters.DeviceIoControl.IoControlCode) {
	//ADDETION___________________________________________________________________________________________________
	case IOCTL_ADDETION:
		KdPrint(("subrtraction\n"));
		Pnumbers = Irp->AssociatedIrp.SystemBuffer;
		sum = Pnumbers->Number1 + Pnumbers->Number2;
		KdPrint(("Sum is %u\n", sum));
		status = RtlIntegerToUnicodeString(sum, 10, &sumchar);
		if (!NT_SUCCESS(status)) {
			KdPrint(("Errro in RtlIntegerToUnicodeString (0x%08X)\n", status));
			Irp->IoStatus.Status = status;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		outbuf = Irp->AssociatedIrp.SystemBuffer;
		if (stack->Parameters.DeviceIoControl.OutputBufferLength < sumchar.Length) {
			status = STATUS_BUFFER_TOO_SMALL;
			Irp->IoStatus.Status = status;
			Irp->IoStatus.Information = 0;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		RtlCopyMemory(outbuf, sumchar.Buffer, sumchar.Length);
		Irp->IoStatus.Information = sumchar.Length;
		break;
	//MULTIPICATION__________________________________________________________________________________________________
	case IOCTL_MULTPLICATION:
		KdPrint(("subrtraction\n"));
		Pnumbers = Irp->AssociatedIrp.SystemBuffer;
		sum = Pnumbers->Number1 * Pnumbers->Number2;
		KdPrint(("Sum is %u\n", sum));
		status = RtlIntegerToUnicodeString(sum, 10, &sumchar);
		if (!NT_SUCCESS(status)) {
			KdPrint(("Errro in RtlIntegerToUnicodeString (0x%08X)\n", status));
			Irp->IoStatus.Status = status;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		outbuf = Irp->AssociatedIrp.SystemBuffer;
		if (stack->Parameters.DeviceIoControl.OutputBufferLength < sumchar.Length) {
			status = STATUS_BUFFER_TOO_SMALL;
			Irp->IoStatus.Status = status;
			Irp->IoStatus.Information = 0;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		RtlCopyMemory(outbuf, sumchar.Buffer, sumchar.Length);
		Irp->IoStatus.Information = sumchar.Length;
		break;
	//SUBTRACTION___________________________________________________________________________________________________
	case IOCTL_SUBTRACTION:
		KdPrint(("subrtraction\n"));
		Pnumbers = Irp->AssociatedIrp.SystemBuffer;
		sum = Pnumbers->Number1 - Pnumbers->Number2;
		KdPrint(("Sum is %u\n", sum));
		status = RtlIntegerToUnicodeString(sum, 10, &sumchar);
		if (!NT_SUCCESS(status)) {
			KdPrint(("Errro in RtlIntegerToUnicodeString (0x%08X)\n", status));
			Irp->IoStatus.Status = status;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		outbuf = Irp->AssociatedIrp.SystemBuffer;
		if (stack->Parameters.DeviceIoControl.OutputBufferLength < sumchar.Length) {
			status = STATUS_BUFFER_TOO_SMALL;
			Irp->IoStatus.Status = status;
			Irp->IoStatus.Information = 0;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		RtlCopyMemory(outbuf, sumchar.Buffer, sumchar.Length);
		Irp->IoStatus.Information = sumchar.Length;
		break;
	//DVISON___________________________________________________________________________________________________
	case IOCTL_DIVISION:
		KdPrint(("Dvision\n"));
		Pnumbers = Irp->AssociatedIrp.SystemBuffer;
		sum = Pnumbers->Number1 / Pnumbers->Number2;
		KdPrint(("Sum is %u\n", sum));
		status = RtlIntegerToUnicodeString(sum, 10, &sumchar);
		if (!NT_SUCCESS(status)) {
			KdPrint(("Errro in RtlIntegerToUnicodeString (0x%08X)\n", status));
			Irp->IoStatus.Status = status;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		outbuf = Irp->AssociatedIrp.SystemBuffer;
		if (stack->Parameters.DeviceIoControl.OutputBufferLength < sumchar.Length) {
			status = STATUS_BUFFER_TOO_SMALL;
			Irp->IoStatus.Status = status;
			Irp->IoStatus.Information = 0;
			IoCompleteRequest(Irp, IO_NO_INCREMENT);
			return status;
		}
		RtlCopyMemory(outbuf, sumchar.Buffer, sumchar.Length);
		Irp->IoStatus.Information = sumchar.Length;
		break;
	default:
		status = STATUS_INVALID_DEVICE_REQUEST;
		KdPrint(("Function has not been called\n"));
		break;
	}
	Irp->IoStatus.Status = status;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return status;
}

NTSTATUS DriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath) {
	UNREFERENCED_PARAMETER(RegistryPath);
	DriverObject->DriverUnload = DriverUnload;
	DriverObject->MajorFunction[IRP_MJ_CREATE] = KernelCreate;
	DriverObject->MajorFunction[IRP_MJ_CLOSE] = KernelCreate;
	DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = KernelFunction;
	UNICODE_STRING DriverName = RTL_CONSTANT_STRING(L"\\Device\\IOCTLcalc");
	PDEVICE_OBJECT DeviceObject;
	NTSTATUS status = IoCreateDevice(DriverObject, 0, &DriverName, FILE_DEVICE_UNKNOWN, 0, FALSE, &DeviceObject);
	if (!NT_SUCCESS(status)) {
		KdPrint(("Errro in IoCreateDevice (0x%08X)\n", status));
		return status;
	}
	UNICODE_STRING symlink = RTL_CONSTANT_STRING(L"\\??\\IOCTLcalc");
	status = IoCreateSymbolicLink(&symlink, &DriverName);
	if (!NT_SUCCESS(status)) {
		KdPrint(("Errro in IoCreateDevice (0x%08X)\n", status));
		IoDeleteDevice(DeviceObject);
		IoDeleteSymbolicLink(&symlink);
		return status;
	}

	return STATUS_SUCCESS;
}