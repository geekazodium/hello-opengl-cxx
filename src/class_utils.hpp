#define FORBID_COPY(_class) \
    _class (const _class& tmp) = delete; \
    _class& operator=(const _class& tmp) = delete;
