<template>
  <teleport to="body">
    <div v-if="open" class="modal-overlay" @click.self="onCancel">
      <div class="modal">
        <div class="modal-title">{{ title }}</div>

        <input
          ref="inputRef"
          class="modal-input"
          type="text"
          v-model="localValue"
          :placeholder="placeholder"
          @keydown.enter.prevent="onOk"
          @keydown.esc.prevent="onCancel"
        />

        <div v-if="error" class="modal-error">{{ error }}</div>

        <div class="modal-actions">
          <button class="modal-btn" type="button" @click="onCancel">
            キャンセル
          </button>
          <button class="modal-btn primary" type="button" @click="onOk">
            OK
          </button>
        </div>
      </div>
    </div>
  </teleport>
</template>

<script setup>
import { ref, watch, nextTick } from 'vue'

/**
 * AddPoseDialog
 * 汎用テキスト入力ダイアログ
 *
 * v-model:open  Boolean
 * v-model:value String
 */

const props = defineProps({
  open: { type: Boolean, default: false },
  value: { type: String, default: '' },
  title: { type: String, default: '名前を入力' },
  placeholder: { type: String, default: '' },
})

const emit = defineEmits(['update:open', 'update:value', 'confirm', 'cancel'])

const localValue = ref(props.value)
const error = ref('')
const inputRef = ref(null)

watch(
  () => props.open,
  async (v) => {
    if (v) {
      error.value = ''
      localValue.value = props.value ?? ''
      await nextTick()
      inputRef.value?.focus?.()
    }
  }
)

watch(
  () => props.value,
  (v) => {
    localValue.value = v
  }
)

function onOk() {
  const v = String(localValue.value ?? '').trim()

  // 必須チェック
  if (!v) {
    error.value = '入力してください'
    inputRef.value?.focus?.()
    return
  }

  // 半角(ASCII)のみチェック（スペース無し）
  // 許可: 0x21(!)〜0x7E(~)
  // ※スペースも許可したい場合は \x20 を範囲に含めてください
  const isHalfWidthAscii = /^[\x21-\x7E]+$/.test(v)
  if (!isHalfWidthAscii) {
    error.value = '半角文字のみで入力してください。'
    inputRef.value?.focus?.()
    return
  }

  error.value = ''
  emit('update:value', v)
  emit('confirm', v)
  emit('update:open', false)
}

function onCancel() {
  emit('cancel')
  emit('update:open', false)
}
</script>

<style scoped>
.modal-overlay {
  position: fixed;
  inset: 0;
  background: rgba(0, 0, 0, 0.35);
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 9999;
}

.modal {
  width: min(420px, calc(100vw - 32px));
  background: #ffffff;
  border-radius: 12px;
  padding: 16px;
  border: 1px solid rgba(0, 0, 0, 0.12);
  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.25);
}

.modal-title {
  font-size: 16px;
  font-weight: 700;
  margin-bottom: 10px;
}

.modal-input {
  width: 100%;
  box-sizing: border-box; /* 追加: padding/borderを含めて幅計算 */
  padding: 10px;
  border-radius: 8px;
  border: 1px solid #bbb;
  font-size: 14px;
}

.modal-input:focus {
  border-color: #3b82f6;
}

.modal-error {
  margin-top: 8px;
  color: #b91c1c;
  font-size: 13px;
}

.modal-actions {
  display: flex;
  gap: 10px;
  justify-content: flex-end;
  margin-top: 14px;
}

.modal-btn {
  padding: 8px 12px;
  border-radius: 10px;
  border: 1px solid #bbb;
  background: #fff;
  cursor: pointer;
}

.modal-btn.primary {
  border-color: #2563eb;
}
</style>