#include <ntddk.h>
#include <wdmsec.h>

#include "wsx1_driver_protocol.h"

#define WSX1_NT_DEVICE_NAME L"\\Device\\WSX1"
#define WSX1_DOS_DEVICE_NAME L"\\DosDevices\\WSX1"

static PDEVICE_OBJECT g_Wsx1DeviceObject = NULL;
static UNICODE_STRING g_Wsx1SymbolicLink;

static const GUID GUID_DEVCLASS_WSX1 =
{ 0x8e6f8f21, 0x5c9b, 0x4b91, { 0x9d, 0x3a, 0x6f, 0x2b, 0x7c, 0x11, 0x40, 0xa1 } };

static NTSTATUS Wsx1CompleteIrp(
    _Inout_ PIRP Irp,
    _In_ NTSTATUS Status,
    _In_ ULONG_PTR Information
)
{
    Irp->IoStatus.Status = Status;
    Irp->IoStatus.Information = Information;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return Status;
}

static NTSTATUS Wsx1UnsupportedDispatch(
    _In_ PDEVICE_OBJECT DeviceObject,
    _Inout_ PIRP Irp
)
{
    UNREFERENCED_PARAMETER(DeviceObject);
    return Wsx1CompleteIrp(Irp, STATUS_INVALID_DEVICE_REQUEST, 0);
}

static NTSTATUS Wsx1CreateClose(
    _In_ PDEVICE_OBJECT DeviceObject,
    _Inout_ PIRP Irp
)
{
    UNREFERENCED_PARAMETER(DeviceObject);
    return Wsx1CompleteIrp(Irp, STATUS_SUCCESS, 0);
}

static NTSTATUS Wsx1DeviceControl(
    _In_ PDEVICE_OBJECT DeviceObject,
    _Inout_ PIRP Irp
)
{
    PIO_STACK_LOCATION stack;
    ULONG inputLength;
    ULONG outputLength;
    PVOID systemBuffer;

    UNREFERENCED_PARAMETER(DeviceObject);

    stack = IoGetCurrentIrpStackLocation(Irp);
    inputLength = stack->Parameters.DeviceIoControl.InputBufferLength;
    outputLength = stack->Parameters.DeviceIoControl.OutputBufferLength;
    systemBuffer = Irp->AssociatedIrp.SystemBuffer;

    switch (stack->Parameters.DeviceIoControl.IoControlCode) {
    case IOCTL_WSX1_QUERY_VERSION:
    {
        PWSX1_QUERY_VERSION_OUTPUT output;

        if (inputLength != 0) {
            return Wsx1CompleteIrp(Irp, STATUS_INVALID_PARAMETER, 0);
        }
        if (outputLength < (ULONG)sizeof(WSX1_QUERY_VERSION_OUTPUT) ||
            systemBuffer == NULL) {
            return Wsx1CompleteIrp(Irp, STATUS_BUFFER_TOO_SMALL, 0);
        }

        output = (PWSX1_QUERY_VERSION_OUTPUT)systemBuffer;
        RtlZeroMemory(output, sizeof(*output));
        output->Size = (ULONG)sizeof(*output);
        output->ProtocolMajor = WSX1_PROTOCOL_MAJOR;
        output->ProtocolMinor = WSX1_PROTOCOL_MINOR;
        output->Capabilities =
            WSX1_CAPABILITY_VERSION_QUERY | WSX1_CAPABILITY_PING;

        return Wsx1CompleteIrp(
            Irp, STATUS_SUCCESS, (ULONG_PTR)sizeof(*output));
    }

    case IOCTL_WSX1_PING:
    {
        PWSX1_PING_INPUT request;
        PWSX1_PING_OUTPUT response;
        ULONGLONG nonce;

        if (inputLength != (ULONG)sizeof(WSX1_PING_INPUT)) {
            return Wsx1CompleteIrp(Irp, STATUS_INVALID_PARAMETER, 0);
        }
        if (outputLength < (ULONG)sizeof(WSX1_PING_OUTPUT) ||
            systemBuffer == NULL) {
            return Wsx1CompleteIrp(Irp, STATUS_BUFFER_TOO_SMALL, 0);
        }

        request = (PWSX1_PING_INPUT)systemBuffer;
        if (request->Size != (ULONG)sizeof(*request) ||
            request->Reserved != 0) {
            return Wsx1CompleteIrp(Irp, STATUS_INVALID_PARAMETER, 0);
        }

        /* Save the input before replacing the METHOD_BUFFERED system buffer. */
        nonce = request->Nonce;
        response = (PWSX1_PING_OUTPUT)systemBuffer;
        RtlZeroMemory(response, sizeof(*response));
        response->Size = (ULONG)sizeof(*response);
        response->Status = WSX1_PING_STATUS_OK;
        response->Nonce = nonce;

        return Wsx1CompleteIrp(
            Irp, STATUS_SUCCESS, (ULONG_PTR)sizeof(*response));
    }

    default:
        return Wsx1CompleteIrp(Irp, STATUS_INVALID_DEVICE_REQUEST, 0);
    }
}

static VOID Wsx1Unload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNREFERENCED_PARAMETER(DriverObject);

    IoDeleteSymbolicLink(&g_Wsx1SymbolicLink);
    if (g_Wsx1DeviceObject != NULL) {
        IoDeleteDevice(g_Wsx1DeviceObject);
        g_Wsx1DeviceObject = NULL;
    }
}

NTSTATUS DriverEntry(
    _In_ PDRIVER_OBJECT DriverObject,
    _In_ PUNICODE_STRING RegistryPath
)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING sddl;
    ULONG index;

    UNREFERENCED_PARAMETER(RegistryPath);

    for (index = 0; index <= IRP_MJ_MAXIMUM_FUNCTION; ++index) {
        DriverObject->MajorFunction[index] = Wsx1UnsupportedDispatch;
    }

    DriverObject->MajorFunction[IRP_MJ_CREATE] = Wsx1CreateClose;
    DriverObject->MajorFunction[IRP_MJ_CLEANUP] = Wsx1CreateClose;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = Wsx1CreateClose;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = Wsx1DeviceControl;
    DriverObject->DriverUnload = Wsx1Unload;

    RtlInitUnicodeString(&deviceName, WSX1_NT_DEVICE_NAME);
    RtlInitUnicodeString(&g_Wsx1SymbolicLink, WSX1_DOS_DEVICE_NAME);
    RtlInitUnicodeString(&sddl, L"D:P(A;;GA;;;SY)(A;;GA;;;BA)");

    status = IoCreateDeviceSecure(
        DriverObject, 0, &deviceName, WSX1_DEVICE_TYPE,
        FILE_DEVICE_SECURE_OPEN, FALSE, &sddl,
        &GUID_DEVCLASS_WSX1, &g_Wsx1DeviceObject);

    if (!NT_SUCCESS(status)) {
        return status;
    }

    status = IoCreateSymbolicLink(&g_Wsx1SymbolicLink, &deviceName);
    if (!NT_SUCCESS(status)) {
        IoDeleteDevice(g_Wsx1DeviceObject);
        g_Wsx1DeviceObject = NULL;
        return status;
    }

    g_Wsx1DeviceObject->Flags &= ~DO_DEVICE_INITIALIZING;
    return STATUS_SUCCESS;
}
