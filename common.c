#include "kernel.h"
#include "common.h"                                                                        

void kputc(char symbol) {
    sbi_call(symbol, 0, 0, 0, 0, 0, 0, 1);
}

void* kmemset(void* dst, char c, size_t n) {
    uint8_t* d8 = (uint8_t *)dst;
    uint8_t c8 = (uint8_t)c;

    while (n > 0 && ((uintptr_t)d8 & 3) != 0) {
        *d8++ = c8;
        n--;
    }

    if (n >= 4) {
        uint32_t* d32 = (uint32_t *)d8;
        uint32_t c32 = c8  | (c8 << 8) | (c8 << 16) | (c8 << 24);

        while (n >= 16) {
            d32[0] = c32;
            d32[1] = c32;
            d32[2] = c32;
            d32[3] = c32;
            d32 += 4;
            n -= 16;
        }

        while (n >= 4) {
            *d32++ = c32;
            n -= 4;
        }

        d8 = (uint8_t *)d32;
    }

    while (n > 0) {
        *d8++ = c8;
        n--;
    }
    return dst;

}

void* kmemcpy(void* restrict dst, const void* restrict src, size_t n) {
    uint8_t* d8 = (uint8_t *)dst;
    const uint8_t* s8 = (const uint8_t *)src;

    while (n > 0 && ((uintptr_t)d8 & 3 ) != 0) {
        *d8++ = *s8++;
        n--;
    }

    if (((uintptr_t)s8 & 3) == 0) {
        uint32_t* d32 = (uint32_t *) d8;
        const uint32_t* s32 = (const uint32_t *) s8;

        while (n >= 16) {
            d32[0] = s32[0];
            d32[1] = s32[1];
            d32[2] = s32[2];
            d32[3] = s32[3];
            d32 += 4;
            s32 += 4;
            n -= 16;
        }

        while (n >= 4) {
            *d32++ = *s32++;
            n -= 4;
        }

        d8 = (uint8_t *) d32;
        s8 = (const uint8_t *) s32;
    }

    while (n > 0) {
        *d8++ = *s8++;
        n--;
    } 

    return dst;
}

char* kstrcpy(char* dst, const char* src) {
    uint32_t n = 0;
    while (*src != '\0') {
        *dst++ = *src++;
        n++;
    }
    *dst = '\0';
    return dst - n;
}


int kstrcmp(const char* str1, const char* str2) {
    while (*str1 == *str2) {
        if (*str1 == '\0' && *str1 == *str2) {
            return 0;
        }
        str1++;
        str2++;
    }
    
    return *(unsigned char*)str1 - *(unsigned char *)str2;
} 

void kprintf(char* fmt, ...) {
    __builtin_va_list va_list;
    __builtin_va_start(va_list, fmt);

    while(*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch(*fmt) {
                case '\0': {
                    kputc('%');
                    goto end;
                }

                case '%': {
                    kputc('%');
                    break;
                }


                /* -- string -- */
                case 's': {
                    uint8_t* symbol = __builtin_va_arg(va_list, uint8_t*);
                    while(*symbol) {
                        kputc(*symbol);
                        symbol++;
                    }
                    break;
                }

                /* -- integer -- */
                case 'd': {
                    int32_t value = __builtin_va_arg(va_list, int32_t);
                    if (value < 0) {
                        kputc('-');
                        value = -value;
                    }

                    int32_t div = 1;
                    while (value / div > 9) {
                        div *= 10;
                    }

                    while (div > 0) {
                        kputc('0' + (value / div));
                        value %= div;
                        div /= 10;
                    }
                    break;
                }
               /* -- hex -- */

                case 'x': {
                    uint32_t hex_value = __builtin_va_arg(va_list, uint32_t);
                    uint8_t hex_format[] = "0123456789ABCDEF";
                    kputc('0');
                    kputc('x');
                    for (uint32_t i = 1; i < 9; i++) {
                        uint8_t half_byte = (hex_value >> (32 - (i * 4))) & 0x000F;
                        kputc(hex_format[half_byte]);
                    }
                    break;
                }

                default:
                    kputc(*fmt);
            }
        } else kputc(*fmt);
        fmt++;
    }
end:
    __builtin_va_end(va_list);
}
