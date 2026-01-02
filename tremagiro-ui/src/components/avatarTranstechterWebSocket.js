// src/composables/useWebSocket.js
import { ref, onMounted, onBeforeUnmount, watch } from 'vue'

export function useWebSocket(urlRef, options = {}) {
  const {
    autoConnect = true,
    reconnect = true,
    reconnectDelayMs = 1000,
    maxQueue = 200,
    onMessage,
    onOpen,
    onClose,
    onError,
  } = options

  const ws = ref(null)
  const readyState = ref(WebSocket.CLOSED)
  const queue = ref([])
  const lastError = ref(null)

  let reconnectTimer = null

  function clearReconnectTimer() {
    if (reconnectTimer) {
      clearTimeout(reconnectTimer)
      reconnectTimer = null
    }
  }

  function flushQueue() {
    const sock = ws.value
    if (!sock || sock.readyState !== WebSocket.OPEN) return
    while (queue.value.length) {
      sock.send(queue.value.shift())
    }
  }

  function connect() {
    clearReconnectTimer()
    const url = typeof urlRef === 'function' ? urlRef() : urlRef?.value ?? urlRef
    if (!url) return

    try {
      const sock = new WebSocket(url)
      ws.value = sock
      readyState.value = sock.readyState

      sock.addEventListener('open', (ev) => {
        readyState.value = sock.readyState
        flushQueue()
        onOpen?.(ev)
      })

      sock.addEventListener('message', (ev) => {
        onMessage?.(ev)
      })

      sock.addEventListener('error', (ev) => {
        lastError.value = ev
        onError?.(ev)
      })

      sock.addEventListener('close', (ev) => {
        readyState.value = WebSocket.CLOSED
        ws.value = null
        onClose?.(ev)

        if (reconnect) {
          clearReconnectTimer()
          reconnectTimer = setTimeout(() => connect(), reconnectDelayMs)
        }
      })
    } catch (e) {
      lastError.value = e
      onError?.(e)
      if (reconnect) {
        clearReconnectTimer()
        reconnectTimer = setTimeout(() => connect(), reconnectDelayMs)
      }
    }
  }

  function close() {
    clearReconnectTimer()
    if (ws.value) {
      try { ws.value.close() } catch (_) {}
    }
    ws.value = null
    readyState.value = WebSocket.CLOSED
  }

  function send(data) {
    // data: string | object
    const payload = typeof data === 'string' ? data : JSON.stringify(data)

    const sock = ws.value
    if (sock && sock.readyState === WebSocket.OPEN) {
      sock.send(payload)
      return true
    }

    // not open: queue it
    queue.value.push(payload)
    if (queue.value.length > maxQueue) queue.value.shift()
    return false
  }

  // URLが変わったら繋ぎ直し（必要なら）
  watch(
    () => (typeof urlRef === 'function' ? urlRef() : urlRef?.value ?? urlRef),
    (newUrl, oldUrl) => {
      if (!autoConnect) return
      if (newUrl === oldUrl) return
      close()
      if (newUrl) connect()
    }
  )

  onMounted(() => {
    if (autoConnect) connect()
  })
  onBeforeUnmount(() => close())

  return {
    ws,
    readyState,
    lastError,
    connect,
    close,
    send,
  }
}
