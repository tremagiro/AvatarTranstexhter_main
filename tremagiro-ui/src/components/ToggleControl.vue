<template>
  <div class="toggle-control" :style="style">
    <label class="toggle">
      <input
        type="checkbox"
        :checked="modelValue"
        :disabled="disabled"
        @change="onChange"
      />
      <span class="label">{{ label }}</span>
    </label>
  </div>
</template>

<script setup>
import { nextTick } from 'vue'
const props = defineProps({
  /** チェック状態（親と同期したい場合） */
  modelValue: { type: Boolean, default: false },

  /** 右側に出すラベル */
  label: { type: String, default: '' },

  /** 送信時に識別するキー */
  keyId: { type: String, required: true },

  /** 親から渡す WebSocket 送信関数（send(payload)） */
  send: { type: Function, default: null },

  /** 無効化 */
  disabled: { type: Boolean, default: false },

  /** style を props で受けたい場合（任意） */
  style: { type: [String, Object, Array], default: null },
})

const emit = defineEmits(['update:modelValue', 'change'])

// 親からref経由で操作したい場合に使う
// usage: toggleRef.value?.setChecked(true, { send: true })
async function setChecked(next, { send = false } = {}) {
  const v = !!next

  // v-model を更新（親側の状態を更新）
  emit('update:modelValue', v)
  emit('change', v)

  // 親の状態が反映されてDOMが更新されるのを待つ（任意）
  await nextTick()

  if (send) {
    props.send?.({
      key: props.keyId,
      value: v,
      disabled: false,
    })
    console.log('[ToggleControl] send(programmatic)', { key: props.keyId, value: v })
  }
}

defineExpose({ setChecked })

function onChange(e) {
  const next = !!e.target.checked

  // 親に反映（v-model用）
  emit('update:modelValue', next)
  emit('change', next)

  // 変更のたびに送信
  props.send?.({
    key: props.keyId,
    value: next,
    disabled: false
  })
  console.log(props.keyId, "change move enable/disable")

  console.log('[ToggleControl] send', { key: props.keyId, value: next })
}
</script>

<style scoped>
.toggle-control{
  position: absolute; /* 親から left/top 指定する前提 */
  z-index: 2;
  display: inline-flex;
}

.toggle{
  display: inline-flex;
  align-items: center;
  gap: 8px;
  user-select: none;
  background: rgba(255,255,255,0.92);
  border: 1px solid #e6e6e6;
  border-radius: 10px;
  padding: 8px 10px;
  box-shadow: 0 1px 2px rgba(0,0,0,0.05);
}

.toggle input{
  transform: scale(1.15);
}

.label{
  font-size: var(--font-size, 13px);      /* ←必要ならここで小さく/大きく */
  color: var(--label-color, #222);
  white-space: nowrap;
}
</style>
