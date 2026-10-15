#ifndef PORT_LOG_H
#define PORT_LOG_H
/* Set PORT_TRACE_STUBS=1 in the environment to log the first call to each stub. */
void port_stub_hit(const char *name, int *seen);
#define PORT_STUB(n) do { static int seen_; port_stub_hit(n, &seen_); } while (0)
#endif
