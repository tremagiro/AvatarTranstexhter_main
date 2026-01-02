<template>
  <div ref="stage" class="stage">
    <div class="canvas" :style="canvasStyle">
      <img src="/tremagiro.png" alt="tremagiro" class="bg" />

      <div class="controls-area">
        <SliderControl
          class="ctrl"
          :style="{ left: '200px', top: '120px', width: '350px' }"
          v-model:modelValue="pitch"
          v-model:disabled="hold"
          :step="1"
          label="左ピッチ軸"
          key-joint="left_pitch"
          ws-url="ws://192.168.4.1:81"
        />
      </div>

    </div>
  </div>
</template>

<script setup>
  import { ref, computed, onMounted, onBeforeUnmount } from 'vue'
  import SliderControl from './components/SliderControl.vue'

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
  width: 100%; 
  height: 100%; 
  object-fit: contain; 
  pointer-events: none;
} 
.overlay{ display:none }
/* .controls-area{
  position: absolute;
  left: 60px;
  top: 60px;
  width: 720px;
  margin: 0;
  z-index: 2;
} */
</style>
