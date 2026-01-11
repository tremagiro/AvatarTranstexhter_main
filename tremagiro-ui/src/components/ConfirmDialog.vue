<template>
  <teleport to="body">
    <div v-if="open" class="modal-overlay" @click.self="onNo">
      <div class="modal">
        <div class="modal-title">{{ title }}</div>

        <div class="modal-message">
          {{ message }}
        </div>

        <div class="modal-actions">
          <button
            class="modal-btn"
            type="button"
            @click="onNo"
          >
            {{ noLabel }}
          </button>
          <button
            class="modal-btn primary"
            type="button"
            @click="onYes"
          >
            {{ yesLabel }}
          </button>
        </div>
      </div>
    </div>
  </teleport>
</template>

<script setup>
/**
 * ConfirmDialog
 *
 * props:
 *  - open        : Boolean (v-model:open)
 *  - title       : String
 *  - message     : String
 *  - yesLabel    : String (default: はい)
 *  - noLabel     : String (default: いいえ)
 *
 * emits:
 *  - update:open
 *  - confirm     : 'yes' | 'no'
 */

const props = defineProps({
  open: { type: Boolean, default: false },
  title: { type: String, default: '確認' },
  message: { type: String, default: '' },
  yesLabel: { type: String, default: 'はい' },
  noLabel: { type: String, default: 'いいえ' },
})

const emit = defineEmits(['update:open', 'confirm'])

function close() {
  emit('update:open', false)
}

function onYes() {
  emit('confirm', 'yes')
  close()
}

function onNo() {
  emit('confirm', 'no')
  close()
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
  margin-bottom: 12px;
}

.modal-message {
  font-size: 14px;
  line-height: 1.6;
  margin-bottom: 16px;
  white-space: pre-wrap;
}

.modal-actions {
  display: flex;
  gap: 10px;
  justify-content: flex-end;
}

.modal-btn {
  padding: 8px 14px;
  border-radius: 10px;
  border: 1px solid #bbb;
  background: #fff;
  cursor: pointer;
  font-size: 14px;
}

.modal-btn.primary {
  border-color: #2563eb;
}
</style>