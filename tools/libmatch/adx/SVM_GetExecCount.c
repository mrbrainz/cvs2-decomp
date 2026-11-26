extern volatile int svm_exec_cnt[];

int SVM_GetExecCount(int id) {
    if ((unsigned int)id >= 5) {
        return 0;
    }
    return svm_exec_cnt[id];
}
