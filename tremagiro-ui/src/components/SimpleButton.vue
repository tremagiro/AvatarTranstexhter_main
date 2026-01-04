<template>
  <div class="simple-button-control">

    <button
      class="simple-btn"
      :disabled="disabled"
      @click="onClick"
    >
      {{label }}
    </button>
  </div>
</template>

<script setup>
import { onMounted } from 'vue'
import { useWebSocket } from '@/components/avatarTranstechterWebSocket.js'

const props = defineProps({
  label: { type: String, default: '' },      
  keyId: { type: String, required: true },
  send: { type: Function, default: null },
  disabled: { type: Boolean, default: false }
})

const { connect, send } = useWebSocket(props.wsUrl)

onMounted(() => connect())

function onClick() {
  props.send?.({
    key: props.keyId,
    value: 0,
    disabled: false
  })
  console.log(props.keyId, "tremagiro info")
}
</script>

<style scoped>
.simple-button-control{
  position: absolute; 
  display: flex;
  flex-direction: column;
}

.simple-btn{
  padding: 10px 16px;
  font-size: 16px;
  border-radius: 8px;
  background: var(--btn-bg-color, #fdfdfd);
  cursor: pointer;
  color: var(--btn-text-color, #000);
}   

.simple-btn:active{
  background: #e0e0e0;
}
</style>