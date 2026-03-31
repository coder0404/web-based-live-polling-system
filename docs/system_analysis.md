# System Analysis and Evaluation

## 1. TCP Connection Establishment & TLS Handshake
The system uses the standard TCP 3-way handshake to establish a reliable, full-duplex byte stream. Immediately following the TCP handshake, the client and server negotiate a TLS 1.3/1.2 session. `OpenSSL` is used server-side alongside non-blocking sockets (`O_NONBLOCK`). Since the sockets are non-blocking, `SSL_do_handshake()` may return `SSL_ERROR_WANT_READ` or `SSL_ERROR_WANT_WRITE`. The event loop (`epoll`) captures `EPOLLIN` / `EPOLLOUT` events to resume the handshake, avoiding thread-blocking behavior and ensuring high concurrency.

## 2. WebSocket Handshake Process
Once TLS is secure, the client issues an HTTP `Upgrade: websocket` GET request. The server reads this request, extracts the `Sec-WebSocket-Key` header, concatenates the WebSocket Magic GUID (`258EAFA5-E914-47DA-95CA-C5AB0DC85B11`), performs a SHA-1 hash, and encodes it in Base64. A status `101 Switching Protocols` is sent back. The connection formally transforms into a WebSocket stream, discarding HTTP context and drastically reducing per-frame overhead.

## 3. Data Framing and Wayland Capture Workflow
Using `grim` (Wayland), screen frames are continuously captured as JPEG binaries to stdout by a dedicated background `pthread`. These JPEGs are read into memory and broadcast identically to all authenticated `client_t` file descriptors connected via `epoll`. The WebSocket framing encapsulates the raw binary data (`Opcode 0x2`) with proper header layouts according to RFC 6455. Because Wayland ensures frame-perfect captures without screen-tearing, the JPEG buffers sent over the wire reliably represent the exact visual layout.

## 4. Socket Options Experimentation
- **`SO_REUSEADDR`**: Crucial for resetting the web server binding instantly after crashes without waiting for the OS to release the socket from the `TIME_WAIT` state.
- **`TCP_NODELAY`**: Disables Nagle's Algorithm. Instead of coalescing packets to save bandwidth, the OS flushes Wayland screenshot bytes onto the wire immediately, ensuring the latency of remote view reflects real-time status.
- **`SO_SNDBUF` & `SO_RCVBUF`**: Increased up to 2MB. During periods of rapid visual change (high entropy frame sizes), the large send buffer is essential to prevent `SSL_write()` from exhausting kernel buffers (`EAGAIN`), enabling seamless concurrent multicasting to multiple viewers without stuttering.

## 5. Security & Stability Under Congestion
- **Sudden Disconnects**: Half-open TCP states or unexpected disconnects drop the `EPOLLRDHUP` event or fail via `SSL_write`. The unauthenticated client's connection resources are cleaned up immediately via `remove_client()`.
- **Database Logging**: State transitions like `CONNECT`, `AUTH`, `AUTH_FAIL`, and `DISCONNECT` are persistently synced to `SQLite`. Real-time frame logging is omitted to avoid I/O bottlenecks. Event logging ensures session tracing integrity.
