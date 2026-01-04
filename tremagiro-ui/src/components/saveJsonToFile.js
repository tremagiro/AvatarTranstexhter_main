// src/utils/saveJsonToFile.js

/**
 * 抽出したJSONを「保存先を選ぶダイアログ」で保存する
 * - Chrome/Edge: File System Access API を使って任意の場所へ保存
 * - 非対応ブラウザ: 自動ダウンロードにフォールバック
 *
 * @param {any} jsonValue - 保存したいJSON（object/array/stringなど）
 * @param {string} suggestedName - 例: "tremagiro_settings.json"
 */
export async function saveJsonWithPicker(jsonValue, suggestedName = 'data.json') {
  const text = JSON.stringify(jsonValue, null, 2)

  // 1) File System Access API（Chrome/Edge系）
  if (typeof window.showSaveFilePicker === 'function') {
    const handle = await window.showSaveFilePicker({
      suggestedName,
      types: [
        {
          description: 'JSON',
          accept: { 'application/json': ['.json'] },
        },
      ],
    })

    const writable = await handle.createWritable()
    await writable.write(text)
    await writable.close()
    return { method: 'picker', filename: handle.name }
  }

  // 2) フォールバック：通常ダウンロード（保存先はブラウザ依存）
  const blob = new Blob([text], { type: 'application/json' })
  const url = URL.createObjectURL(blob)

  const a = document.createElement('a')
  a.href = url
  a.download = suggestedName
  document.body.appendChild(a)
  a.click()
  a.remove()

  URL.revokeObjectURL(url)
  return { method: 'download', filename: suggestedName }
}
