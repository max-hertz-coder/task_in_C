STYPE
bit_reverse(STYPE value)
{
    UTYPE uvalue = (UTYPE) value;
    UTYPE result = 0;
    UTYPE high = 0;
    UTYPE low = 1;
    UTYPE t = 1;
    while (t) {
        high = t;
        t <<= 1;
    }
    while (high) {
        if (uvalue & low) {
            result |= high;
        }
        low <<= 1;
        high >>= 1;
    }
    return (STYPE) result;
}