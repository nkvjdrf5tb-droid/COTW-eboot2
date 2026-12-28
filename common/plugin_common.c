#include "plugin_common.h"
void NotifyStatic(const char* IconUri, const char* text) {
    OrbisNotificationRequest Buffer;
    memset(&Buffer, 0, sizeof(Buffer));
    Buffer.type = NotificationRequest;
    Buffer.unk3 = 0;
    Buffer.useIconImageUri = 1;
    Buffer.targetId = -1;
    snprintf(Buffer.message, sizeof(Buffer.message), "%s", text);
    snprintf(Buffer.iconUri, sizeof(Buffer.iconUri), "%s", IconUri);
    sceKernelSendNotificationRequest(0, &Buffer, sizeof(Buffer), 0);
}
void Notify(const char* IconUri, const char* FMT, ...) {
    OrbisNotificationRequest Buffer;
    memset(&Buffer, 0, sizeof(Buffer));
    va_list args;
    va_start(args, FMT);
    vsnprintf(Buffer.message, sizeof(Buffer.message), FMT, args);
    va_end(args);
    Buffer.type = NotificationRequest;
    Buffer.unk3 = 0;
    Buffer.useIconImageUri = 1;
    Buffer.targetId = -1;
    snprintf(Buffer.iconUri, sizeof(Buffer.iconUri), "%s", IconUri);
    sceKernelSendNotificationRequest(0, &Buffer, sizeof(Buffer), 0);
}
