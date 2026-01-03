<template>
  <div ref="stage" class="stage">
    <div class="canvas" :style="canvasStyle">
      <img src="/TremagiroUi.png" alt="tremagiro" class="bg" />

      <div class="controls-area">
        <SliderControl
          v-for="s in sliderPras"
          class="ctrl"
          :style="{ left: s.style.x, top: s.style.y, width: s.style.width }"
          v-model:disabled="s.disable"
          :step="1"
          :label="s.label"
          :key-joint="s.keyJoint"
          :key="s.keyJoint"
          :min="s.range.min"
          :max="s.range.max"
          :send="send"
        />
      </div>
      <div class="save-button">
        <SaveButton
          label="現在の値を保存"
          key-id="save_settings"
          :style="{ left: '1680px', top: '10px', width: '230px' }"
          :send="send"
          :disabled="hold"
        />
      </div>
      <div class="download-button">
        <DownloadButton
          label="保存した値をダウンロード"
          key-id="download_settings"
          :style="{ left: '1680px', top: '60px', width: '230px' }"
          :send="send"
          :disabled="hold"
        />
      </div>
      <div class="upload-button">
        <UploadButton
          label="JSONファイルを読み込む"
          key-id="load_settings"
          :style="{ left: '1680px', top: '110px', width: '230px' }"
          :send="send"
          :disabled="hold"
        />
      </div>
    </div>
  </div>
</template>

<script setup>
  import { ref, computed, onMounted, onBeforeUnmount, reactive } from 'vue'
  import SliderControl from './components/SliderControl.vue'
  import {websocketURL, sliderPras as sliderPrasRaw } from './data/uiParameter'
  import SaveButton from './components/SaveButton.vue'
  import UploadButton from './components/UploadButton.vue'
  import DownloadButton from './components/DownloadButton.vue'
  import { useWebSocket } from '@/components/avatarTranstechterWebSocket.js'

  const { send, readyState } = useWebSocket(websocketURL, {
    onOpen: () => console.log('[WS] open'),
    onClose: (e) => console.log('[WS] close', e.code),
    onError: (e) => console.log('[WS] error', e),
  })

  const sliderPras = reactive(sliderPrasRaw)

  const pitch = ref(180)
  const hold = ref(false)

  const DESIGN_W = 1920
  const DESIGN_H = 1080

  const stage = ref(null)
  const scale = ref(1)

  function updateScale() {
    if (!stage.value) return
    const w = stage.value.clientWidth
    const h = stage.value.clientHeight
    scale.value = Math.max(w / DESIGN_W, h / DESIGN_H) // 埋める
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
</style>
