#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void *ec_open(const char *path, int threads, int context);
void ec_close(void *handle);
int ec_generate(void *handle, const char *prompt, int max_tokens, void *user, int (*callback)(void *, const char *, int));
#ifdef __cplusplus
}
#endif
