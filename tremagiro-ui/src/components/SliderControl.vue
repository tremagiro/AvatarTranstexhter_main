<template>
  <div class="slider-control">
    <div class="main">
      <label class="label">{{ label }}</label>
       <div class="checkbox-button">
        <label class="checkbox">
            <input type="checkbox" v-model="disabled" />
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
          :disabled="disabled"
        />

        <input
          class="number"
          type="number"
          :min="min"
          :max="max"
          :step="step"
          v-model.number="localValue"
          :disabled="disabled"
        />
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, watch, toRef, computed } from 'vue'
import { useWebSocket } from '@/components/avatarTranstechterWebSocket.js'

const props = defineProps({
  modelValue: { type: Number, default: 0 },
  disabled: { type: Boolean, default: false },
  min: { type: Number, default: 0 },
  max: { type: Number, default: 180 },
  step: { type: Number, default: 1 },
  label: { type: String, default: '' },
  keyJoint: { type: String, default: '' },
  send: { type: Function, default: null }
})

const emit = defineEmits(['update:modelValue', 'update:disabled', 'change'])

const localValue = ref(props.modelValue)
const disabled = toRef(props, 'disabled')

const wsUrlRef = computed(() => props.wsUrl)

const { send } = useWebSocket(wsUrlRef, {
  reconnect: true,
  reconnectDelayMs: 1000,
})

watch(localValue, (v) => {
  if (!disabled.value) emit('update:modelValue', v)
  emit('change', v)

  props.send?.({
    key: props.keyJoint,
    value: v,
    disabled: props.disabled
  })
  console.log("WebSocket message sent:", { keyJoint: props.keyJoint, localValue: localValue.valueq, disabled: props.disabled })
})

watch(() => props.modelValue, (v) => {
  localValue.value = v
})

watch(disabled, (v) => {
  emit('update:disabled', v)
  props.send?.({
    key: props.keyJoint,
    value: localValue.value,
    disabled: v
  })
  console.log("WebSocket message sent:", { keyJoint: props.keyJoint, localValue: localValue.value, disabled: props.disabled })
})  

function decrement() {
  const s = props.step || 1
  const minVal = props.min ?? -Infinity
  const next = Number(localValue.value) - s
  localValue.value = next < minVal ? minVal : next
}

function increment() {
  const s = props.step || 1
  const maxVal = props.max ?? Infinity
  const next = Number(localValue.value) + s
  localValue.value = next > maxVal ? maxVal : next
}
</script>


<style scoped>
.slider-control{ 
    box-sizing:border-box;
    width: 100%; 
    display:block;
    font-family:system-ui, -apple-system, "Segoe UI", Roboto, "Helvetica Neue", Arial;
    border:1px solid #e6e6e6;
    padding:12px;
    border-radius:8px;
    background:#c6e7d9;
    box-shadow:0 1px 2px rgba(0,0,0,0.03);
}
.main{ 
    display:flex; 
    flex-direction:column; 
    gap:6px; 
    flex:1 
}
.label{
    color:#333; 
    font-size:15px;
    font-weight: bold;
}
.controls{
    display:flex; 
    align-items:center; 
    gap:8px 
}
.range{ 
    flex: 1; 
    width: auto; 
    min-width: 200px; 
}
/* .number{ width:84px; padding:6px; border:1px solid #ccc; border-radius:6px } */
.number{
    flex: 0 0 100px;
    font-size: 17px;
}
.checkbox{
    display:flex; 
    align-items:center; 
    gap:6px; 
    color:#333 
}
.checkbox input{ 
    transform:scale(1.1) 
}
.checkbox span{ 
    font-size:14px 
}
.checkbox-button{ 
    display:flex; 
    align-items:center; 
    gap:8px; 
    margin-bottom:6px 
}
</style>
