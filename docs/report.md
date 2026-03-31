# Report

## TCP & Websocket Analysis
The TCP 3-way handshake provides reliable transport, while the TLS negotiation secures the channel. The WebSocket upgrade request seamlessly transitions HTTP over to full-duplex binary framing allowing minimal overhead. This concurrency model driven by `epoll` in edge-triggered mode eliminates thousands of idle threads by safely handling non-blocking callbacks.

## Settings
- SO_REUSEADDR allows rapid testing bypasses TIME_WAIT port locks.
- TCP_NODELAY avoids Nagle's chunking for 20ms+ latency reductions on quick polling clicks.
- KEEPALIVES prevent dead socket memory leaks from half-open client disconnects.

