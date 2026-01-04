<template>
  <div class="slider-control">
    <div class="main">
      <label class="label">{{ label }}</label>

      <div class="checkbox-button">
        <label class="checkbox">
          <input type="checkbox" v-model="localDisabled" />
          <span>値を反映させない</span>
        </label>
        <button type="button" class="btn decrement" @click="decrement">◀️</button>
        <button type="button" class="btn increment" @click="increment">▶️</button>
      </div>

      <div class="controls">
        <input
          class="range"
          type="range"
          :min="min"
          :max="max"
          :step="step"
          v-model.number="localValue"
          :disabled="localDisabled"
        />

        <input
          class="number"
          type="number"
          :min="min"
          :max="max"
          :step="step"
          v-model.number="localValue"
          :disabled="localDisabled"
        />
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, watch } from 'vue'

const props = defineProps({
  modelValue: { type: Number, default: 0 },        // v-model:modelValue
  disabled: { type: Boolean, default: false },     // v-model:disabled
  min: { type: Number, default: 0 },
  max: { type: Number, default: 180 },
  step: { type: Number, default: 1 },
  label: { type: String, default: '' },
  keyJoint: { type: String, default: '' },
  send: { type: Function, default: null },         // 親から渡す send(payload)
})

const emit = defineEmits(['update:modelValue', 'update:disabled', 'change'])

// props は直接変更できないのでローカルにミラーを持つ
const localValue = ref(props.modelValue)
const localDisabled = ref(props.disabled)

// 親→子 同期
watch(() => props.modelValue, (v) => { localValue.value = v })
watch(() => props.disabled, (v) => { localDisabled.value = v })

// 値変更時：emit + send
watch(localValue, (v) => {
  // UI上は常に変わる。親にも反映したいなら update:modelValue は常に投げるのが安定
  emit('update:modelValue', v)
  emit('change', v)

  props.send?.({
    key: props.keyJoint,
    value: v,
    disabled: localDisabled.value,
  })

  console.log('[SliderControl] send', {
    key: props.keyJoint,
    value: v,
    disabled: localDisabled.value,
  })
})

// チェック変更時：emit + send
watch(localDisabled, (v) => {
  emit('update:disabled', v)

  props.send?.({
    key: props.keyJoint,
    value: localValue.value,
    disabled: v,
  })

  console.log('[SliderControl] send(disabled)', {
    key: props.keyJoint,
    value: localValue.value,
    disabled: v,
  })
})

function decrement() {
  const s = props.step || 1
  const next = Number(localValue.value) - s
  localValue.value = Math.max(next, props.min ?? -Infinity)
}

function increment() {
  const s = props.step || 1
  const next = Number(localValue.value) + s
  localValue.value = Math.min(next, props.max ?? Infinity)
}
</script>

<style scoped>
.slider-control{ 
  box-sizing:border-box; width: 100%; 
  display:block; 
  font-family:system-ui, -apple-system, "Segoe UI", Roboto, "Helvetica Neue", Arial; 
  border:1px solid #e6e6e6; 
  padding:12px; 
  border-radius:8px; 
  background:#c6e7d9; 
  box-shadow:0 1px 2px rgba(0,0,0,0.03); 
}
.main{ display:flex; flex-direction:column; gap:6px; flex:1 }
.label{ color:#333; font-size:15px; font-weight: bold; }
.controls{ display:flex; align-items:center; gap:8px }
.range{ flex: 1; width: auto; min-width: 200px; }
/* .number{ width:84px; padding:6px; border:1px solid #ccc; border-radius:6px } */
.number{ flex: 0 0 100px; font-size: 17px; }
.checkbox{ display:flex; align-items:center; gap:6px; color:#333 }
.checkbox input{ transform:scale(1.1) }
.checkbox span{ font-size:14px }
.checkbox-button{ display:flex; align-items:center; gap:8px; margin-bottom:6px } </style>