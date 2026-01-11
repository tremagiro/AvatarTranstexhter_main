// src/components/loadJsonAndSend.js

/**
 * JSONファイルを選んで読み込む
 * - 対応ブラウザ(主にChrome/Edge)なら showOpenFilePicker を優先（OSの「開く」ダイアログ）
 * - 非対応なら input[type=file] にフォールバック
 *
 * ※ showOpenFilePicker / input.click() は必ず「ユーザー操作(クリック)」から呼ぶ必要があります。
 *
 * @param {Object} [opts]
 * @param {boolean} [opts.multiple=false]
 * @param {boolean} [opts.useFsAccessApi=true]
 * @returns {Promise<Array<{ filename: string, text: string, json: any }>>}
 */
export async function pickJsonFiles(opts = {}) {
  const {
    multiple = false,
    useFsAccessApi = true,
  } = opts

  // 1) File System Access API（Chrome/Edgeなど）
  if (useFsAccessApi && typeof window.showOpenFilePicker === 'function') {
    const handles = await window.showOpenFilePicker({
      multiple: Boolean(multiple),
      types: [
        {
          description: 'JSON',
          accept: { 'application/json': ['.json'] },
        },
      ],
    })

    const results = []
    for (const handle of handles) {
      const file = await handle.getFile()
      const text = await file.text()
      const json = JSON.parse(text)
      results.push({ filename: file.name, text, json })
    }
    return results
  }

  // 2) フォールバック: input[type=file]
  const files = await new Promise((resolve, reject) => {
    const input = document.createElement('input')
    input.type = 'file'
    input.accept = 'application/json,.json'
    input.multiple = Boolean(multiple)
    input.style.position = 'fixed'
    input.style.left = '-9999px'

    let settled = false
    let changeFired = false

    const cleanup = () => {
      input.removeEventListener('change', onChange)
      window.removeEventListener('focus', onWindowFocus)
      input.remove()
    }

    const onChange = () => {
      changeFired = true
      try {
        const list = Array.from(input.files || [])
        cleanup()
        if (list.length === 0) {
          settled = true
          reject(new Error('No file selected'))
          return
        }
        settled = true
        resolve(list)
      } catch (e) {
        cleanup()
        settled = true
        reject(e)
      }
    }

    // macOS/Chromeでは「focusが先に戻ってから change が遅れて来る」ことがある
    // 単発判定だと誤ってキャンセル扱いになるため、短時間ポーリングして確定する
    const onWindowFocus = () => {
      window.removeEventListener('focus', onWindowFocus)

      const startedAt = Date.now()
      const timeoutMs = 3000
      const intervalMs = 100

      const tick = () => {
        if (settled) return

        // change が来たなら onChange 側に任せる
        if (changeFired) return

        // change がまだでも files が見える場合がある（環境差）
        if (input.files && input.files.length > 0) {
          onChange()
          return
        }

        // 一定時間経っても何も来なければキャンセル扱い
        if (Date.now() - startedAt >= timeoutMs) {
          cleanup()
          settled = true
          reject(new Error('File selection canceled'))
          return
        }

        setTimeout(tick, intervalMs)
      }

      setTimeout(tick, intervalMs)
    }

    input.addEventListener('change', onChange)
    document.body.appendChild(input)
    window.addEventListener('focus', onWindowFocus)
    input.click()
  })

  const results = []
  for (const file of files) {
    const text = await file.text()
    const json = JSON.parse(text)
    results.push({ filename: file.name, text, json })
  }
  return results
}

/**
 * JSONファイルを選んで読み込み、既存の sendJson で送信する
 *
 * @param {(payload:any)=>void|Promise<void>} sendJson
 * @param {Object} [opts]
 * @param {(json:any, meta:{filename:string,text:string})=>any} [opts.buildPayload]
 * @param {boolean} [opts.useFsAccessApi=true]
 * @returns {Promise<{ filename: string, sentPayload: any }>}
 */
export async function pickJsonAndSend(sendJson, opts = {}) {
  const { buildPayload = (json) => json } = opts

  if (typeof sendJson !== 'function') {
    throw new Error('sendJson must be a function')
  }

  const [picked] = await pickJsonFiles({
    multiple: false,
    useFsAccessApi: opts.useFsAccessApi ?? true,
  })

  const payload = buildPayload(picked.json, { filename: picked.filename, text: picked.text })
  await Promise.resolve(sendJson(payload))
  return { filename: picked.filename, sentPayload: payload }
}

/**
 * JSONファイルを選択し、既存の sendJson（WebSocketスクリプト側）で送信する
 * - この関数はWebSocketの接続/再接続を一切行いません
 *
 * @param {(payload:any)=>void|Promise<void>} sendJson
 * @param {Object} [opts]
 * @param {(json:any, meta:{filename:string,text:string})=>any} [opts.buildPayload]
 * @returns {Promise<{ filename: string, sentPayload: any }>}
 */
export async function pickJsonAndSendUsingSendJson(sendJson, opts = {}) {
  const { buildPayload = (json) => json } = opts
  return await pickJsonAndSend(sendJson, { ...opts, buildPayload })
}