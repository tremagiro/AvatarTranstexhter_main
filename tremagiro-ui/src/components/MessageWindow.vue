<template>
  <div class="toast-host" aria-live="polite" aria-atomic="true">
    <div
      v-for="m in messages"
      :key="m.id"
      class="toast"
      :class="`is-${m.type}`"
    >
      <div class="toast-row">
        <div class="toast-title">{{ m.title }}</div>
        <button class="toast-close" type="button" @click="remove(m.id)">×</button>
      </div>
      <div v-if="m.body" class="toast-body">{{ m.body }}</div>
    </div>
  </div>
</template>

<script setup>
import { computed } from 'vue'

const props = defineProps({
  modelValue: { type: Array, default: () => [] }, // messages
})
const emit = defineEmits(['update:modelValue'])

const messages = computed(() => props.modelValue)

function remove(id) {
  emit('update:modelValue', messages.value.filter(m => m.id !== id))
}
</script>

<style scoped>
.toast-host{
  position: fixed;
  right: 16px;
  top: 16px;
  display: flex;
  flex-direction: column;
  gap: 10px;
  z-index: 9999;
  width: min(420px, 92vw);
  pointer-events: none; /* クリックはトーストだけに */
}
.toast{
  pointer-events: auto;
  border-radius: 12px;
  padding: 12px 12px 10px;
  background: #fff;
  border: 1px solid #e6e6e6;
  box-shadow: 0 10px 24px rgba(0,0,0,.12);
}
.toast-row{
  display:flex;
  align-items:center;
  justify-content:space-between;
  gap: 12px;
}
.toast-title{
  font-weight: 700;
  font-size: 14px;
  color: #111;
}
.toast-body{
  margin-top: 6px;
  font-size: 13px;
  color: #333;
  line-height: 1.35;
  word-break: break-word;
}
.toast-close{
  border:none;
  background:transparent;
  font-size: 18px;
  line-height: 1;
  cursor:pointer;
  color:#666;
}

/* 種別（色はCSS変数で親から上書きも可） */
.toast.is-info    { border-left: 6px solid var(--toast-info, #1976d2); }
.toast.is-success { border-left: 6px solid var(--toast-success, #2e7d32); }
.toast.is-warn    { border-left: 6px solid var(--toast-warn, #ed6c02); }
.toast.is-error   { border-left: 6px solid var(--toast-error, #d32f2f); }
</style>
