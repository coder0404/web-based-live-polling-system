# Live Polling System - Server & Client

This is a Web-Based Live Polling System demonstrating:
- Custom TCP socket handling and event loops (`epoll`)
- Custom WebSocket upgrade and frame masking/unmasking over TLS
- Protocol design (auth, validation, broadcasting)
- SQLite database integration for data persistence and event logging

## Prerequisites
- Linux Environment (tested on modern distributions)
- `gcc` compiler
- Development headers for OpenSSL (`libssl-dev` or `openssl-devel`)
- Development headers for SQLite3 (`libsqlite3-dev` or `sqlite-devel`)

## 1. Setup the Server

1. Open a terminal and navigate to the `server` directory:
   ```bash
   cd server
   ```

2. Generate a self-signed TLS certificate (required for `wss://` secure WebSockets):
   ```bash
   openssl req -x509 -newkey rsa:4096 -keyout server.key -out server.crt -days 365 -nodes -subj "/CN=localhost"
   ```

3. Build the server using the provided Makefile:
   ```bash
   make
   ```

4. Run the server:
   ```bash
   ./polling_server
   ```
   *The server will start listening on port 8080.*

## 2. Using the Client

1. Open your web browser (Chrome, Firefox, etc.).
2. Because the server uses a *self-signed certificate*, your browser will block the WebSocket connection initially. You **must** manually bypass this warning:
   - Navigate to `https://localhost:8080` in your browser.
   - You will see a "Your connection is not private" or similar warning.
   - Click "Advanced" -> "Proceed to localhost (unsafe)" or "Accept the Risk and Continue".
   - The server will just drop the connection, which is fine! You just needed to tell the browser to trust the local certificate.
3. Open the `client/index.html` file in your browser (you can double click it in your file explorer or serve it via a simple Python HTTP server like `python3 -m http.server 8000`).

## 3. Interacting

1. Enter a generic username in the top right and click **Login**.
2. Assuming the connection succeeds, the option buttons will unlock.
3. Click an option to cast your vote.
4. The vote goes to the custom C server, is recorded atomically in `sqlite3`, and the new comprehensive poll result is broadcasted back down to all connected clients immediately updating the chart!

## Notes
- To reset the poll and logs, simply delete the `server/polling_system.db` file and restart the server.
- The repository relies heavily on custom network programming techniques and demonstrates advanced C integrations avoiding heavy abstraction frameworks. 