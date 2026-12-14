#ifndef CM_ABI_H
#define CM_ABI_H

/**
 * This macro sets the needed flags so that a function can be called from
 * Android code. Mainly this is just making sure the function uses the SysV
 * calling convention.
 */
#define ANDROID_ABI __attribute__ ((sysv_abi))

#endif
