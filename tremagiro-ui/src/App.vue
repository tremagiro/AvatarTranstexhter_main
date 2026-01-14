<template>
  <div ref="stage" class="stage">
    <div class="canvas" :style="canvasStyle">
      <img src="/TremagiroUi.png" alt="tremagiro" class="bg" />

      <div class="controls-area">
        <SliderControl
          v-for="s in sliderPras"
          :key="s.keyJoint"
          v-model:modelValue="s.value"
          v-model:disabled="s.disable"
          class="ctrl"
          :style="{ left: s.style.x, top: s.style.y, width: s.style.width }"
          :label="s.label"
          :key-joint="s.keyJoint"
          :min="s.range.min"
          :max="s.range.max"
          :send="send"
        />
      </div>
      <div class="save-button">
        <SimpleButton
          label="現在の値を保存"
          key-id="save"
          :style="{ left: '1680px', top: '10px', width: '230px',
            '--btn-bg-color': '#0096ed',
            '--btn-text-color': 'white'
          }"
          :send="send"
        />
      </div>
      <div class="download-button">
        <SimpleButton
          label="保存した値をダウンロード"
          key-id="download"
          :style="{ left: '1680px', top: '60px', width: '230px' ,
            '--btn-bg-color': '#124cca',
            '--btn-text-color': 'white'
          }"
          :send="send"
        />
      </div>
      <div class="upload-button">
        <SimpleButton
          label="JSONファイルを読み込む"
          key-id="input"
          :style="{ left: '1680px', top: '110px', width: '230px',
            '--btn-bg-color': '#03288c',
            '--btn-text-color': 'white'
          }"
          :send="() => {}"
          @click.stop="onUploadButtonClick"
        />
      </div>
      <MessageWindow v-model="toasts" />
      <ToggleControl
        label="動作を有効にする"
        key-id="move-enable"
        :send="send"
        :style="{ left: '800px', top: '10px', '--font-size': '30px' }"
        v-model="moveEnable"
      />
      <PoseListControl
        :style="{
          position: 'absolute',
          left: '10px',
          top: '10px',
          width: '200px',
          height: '220px'
        }"
        label="ポーズ"
        :options="poseList"
        v-model="selectedPose"
        keyJoint="poseList"
        :sendJson="sendJson"
        buttonLeftAction="addPose"
        buttonRightAction="deletePose"
        extraLabel="ポーズタイプ"
        :extraOptions="someArray"
        extraKeyJoint="poseType"
        v-model:extraModelValue="selectedSubPose"
      />
    </div>
  </div>
</template>

<script setup>
  import { ref, computed, onMounted, onBeforeUnmount, reactive } from 'vue'
  import SliderControl from './components/SliderControl.vue'
  import { websocketURL, sliderPras as sliderPrasRaw } from './data/uiParameter'
  import { useWebSocket } from '@/components/avatarTranstechterWebSocket.js'
  import SimpleButton from './components/SimpleButton.vue'
  import MessageWindow from './components/MessageWindow.vue'
  import { saveJsonWithPicker } from './components/saveJsonToFile'
  import ToggleControl from './components/ToggleControl.vue'
  import PoseListControl from './components/PoseListControl.vue'
  import { pickJsonFiles } from './components/loadJsonAndSend'

  const toasts = ref([])
  const moveEnable = ref(false)
  const poseList = ref([])
  const selectedPose = ref('')
  const moveToggleRef = ref(null)
  const selectedSubPose = ref('')
  const someArray = ['ROOT', 'POSE', 'STATE']

  function onJsonFileLoaded(json, meta) {
    // 受け取ったJSONを、親の sendJson でそのまま送信する
    if (readyState?.value !== WebSocket.OPEN) {
      pushToast({
        type: 'warn',
        title: '送信できません',
        body: `WebSocketがOPENではありません (state=${readyState?.value})`,
        ms: 3000,
      })
      return
    }

    const payload = {
      key: 'upload',
      json,
      filename: meta?.filename,
    }

    sendJson(payload)
    pushToast({ type: 'success', title: '送信完了', body: `JSONを送信しました: ${meta?.filename ?? ''}`, ms: 2000 })
  }

  async function onUploadButtonClick() {
    try {
      const [picked] = await pickJsonFiles({ multiple: false })
      console.log('Picked JSON file:', picked.filename, picked.json)
      onJsonFileLoaded(picked.json, { filename: picked.filename })
    } catch (e) {
      console.error('onUploadButtonClick error:', e)

      const msg = String(e?.message ?? e)
      const isCanceled =
        e?.name === 'AbortError' ||
        msg.includes('File selection canceled') ||
        msg.includes('No file selected')

      if (isCanceled) {
        pushToast({
          type: 'info',
          title: 'キャンセル',
          body: 'ファイル選択をキャンセルしました。',
          ms: 1800,
        })
        return
      }

      pushToast({
        type: 'warn',
        title: '読み込みを中断',
        body: msg,
        ms: 3000,
      })
    }
  }

  // WebSocketのセットアップ
  const { send, readyState } = useWebSocket(websocketURL, {
    reconnect: false,
    onOpen: () => console.log('[WS] open'),
    onClose: (e) => console.log('[WS] close', e.code),
    onError: (e) => console.log('[WS] error', e),
    onMessage: async (ev) => {
      console.log('[WS] recv raw:', ev.data)
      let msg
      try { msg = JSON.parse(ev.data) } catch { return }

      if (msg.task) {
        if (msg.task === 'saved') {
          pushToast({ type: 'success', title: '保存完了', body: '現在の値を保存しました。', ms: 2000 })
        }
        if (msg.task === 'download') {
          const extracted = msg.value
          try {
            const name = `tremagiro_info.json`
            const result = await saveJsonWithPicker(extracted, name)

            pushToast({
              type: 'success',
              title: '保存しました',
              body: `保存方法: ${result.method} / ファイル: ${result.filename}`,
              ms: 2500
            })
          } catch (e) {
            pushToast({
              type: 'warn',
              title: '保存を中断',
              body: e?.name === 'AbortError' ? '保存先の選択をキャンセルしました。' : String(e),
              ms: 2500
            })
          }
        }
        if (msg.task === 'joint') {
          const { id, value, enable } = msg.value
          const slider = sliderPras.find(s => s.keyJoint === id)
          if (slider) {
            slider.value = value
            slider.disable = !enable
          }
        }
        if (msg.task === 'poseNamesList') {
          console.log('[WS] upload pose names')
          const arr = msg.value?.poseNameArray
          if (Array.isArray(arr)) {
            poseList.value = arr
            // 先頭を自動選択したい場合（任意）
            if (arr.length > 0) {
              selectedPose.value = arr[0]
            }
          }
        }
        if (msg.task === 'poseType') {
          const {value} = msg.value
          if (value === 0){
            selectedSubPose.value = 'ROOT'
          }else if (value === 1){
            selectedSubPose.value = 'STATE'
          }else if (value === 2){
            selectedSubPose.value = 'POSE' 
          }
        }
        if (msg.task === 'dispPoseKey') {
          const {value} = msg.value
          selectedPose.value = value
        }
        if (msg.task === 'powerEnable') {
          // 電源オン
          moveEnable.value = true
        }
        if (msg.task === 'powerDisable') {
          // 電源オフ
          moveEnable.value = false
        }
        if ("deletePose-failure" === msg.task) {
          pushToast({
            type: 'warn',
            title: 'ポーズ削除失敗',
            body: msg.value?.reason || '不明な理由',
            ms: 3000
          })
        }
        if ("addPose-failure" === msg.task) {
          pushToast({
            type: 'warn',
            title: 'ポーズ追加失敗',
            body: msg.value?.reason || '不明な理由',
            ms: 3000
          })
        }
        if ("addPose-success" === msg.task) {
          pushToast({
            type: 'success',
            title: 'ポーズ追加成功',
            body: 'ポーズの追加に成功しました。',
            ms: 2000
          })
        }
        if ("deletePose-success" === msg.task) {
          pushToast({
            type: 'success',
            title: 'ポーズ削除成功',
            body: 'ポーズの削除に成功しました。',
            ms: 2000
          })
        }
      }
    },
  })

  // sendJson: 既存WebSocket送信関数(send)をラップして、常にJSON文字列として送る
  function sendJson(obj) {
    send(JSON.stringify(obj))
  }

  const sliderPras = reactive(sliderPrasRaw)

  const DESIGN_W = 1920
  const DESIGN_H = 1080

  const stage = ref(null)
  const scale = ref(1)

  function updateScale() {
    if (!stage.value) return
    const w = stage.value.clientWidth
    const h = stage.value.clientHeight
    scale.value = Math.max(w / DESIGN_W, h / DESIGN_H)
  }

  onMounted(() => {
    updateScale()
    window.addEventListener('resize', updateScale)
  })
  onBeforeUnmount(() => window.removeEventListener('resize', updateScale))

  const canvasStyle = computed(() => ({
    width: `${DESIGN_W}px`,
    height: `${DESIGN_H}px`,
    transform: `scale(${scale.value})`,
    transformOrigin: 'top left'
  }))

  function pushToast({ type = 'info', title = '通知', body = '', ms = 2500 }) {
    const id = crypto?.randomUUID?.() ?? String(Date.now() + Math.random())
    toasts.value = [...toasts.value, { id, type, title, body }]
    setTimeout(() => {
      toasts.value = toasts.value.filter(t => t.id !== id)
    }, ms)
  }
</script>

<style>
html,body,#app{ height:100%; margin:0 }
.ctrl{
  position:absolute;
  z-index:2;
}
.stage{
  width:100vw;
  height:100vh;
  overflow:hidden;
  background:#ffffff;

  display:block;
  align-items:center;
  justify-content:center;
}
.canvas{ 
  position:relative;
}
.bg{
  position: absolute;
  inset: 0;
  transform: scale(0.8) translate(0px, -50px);
} 
.overlay{ display:none }

.upload-button {
  position: relative;
  z-index: 3;
  cursor: pointer;
}
</style>
