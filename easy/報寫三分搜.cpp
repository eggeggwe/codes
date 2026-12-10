long long f(long long x) {
    // 回傳該 x 的函數值 (需為單峰函數)
    return ...; 
}

long long ternary_search_safe(long long l, long long r) {
    // 當區間長度大於 100 時，使用三分搜快速縮小範圍
    while (r - l > 100) {
        long long m1 = l + (r - l) / 3;
        long long m2 = r - (r - l) / 3;
        
        // 此處以求「最小值」為例
        // 若求「最大值」，請改為 if (f(m1) > f(m2))
        if (f(m1) < f(m2)) {
            r = m2;
        } else {
            l = m1;
        }
    }
    
    // 當區間縮小到 100 以內，直接暴力掃描剩下的所有點找最佳解
    long long best_val = f(l);
    // long long best_x = l; // 若需要記錄座標則解除註解
    
    for (long long i = l + 1; i <= r; ++i) {
        long long current_val = f(i);
        if (current_val < best_val) { // 若求最大值改為 current_val > best_val
            best_val = current_val;
            // best_x = i;
        }
    }
    
    return best_val; // 或回傳 best_x
}