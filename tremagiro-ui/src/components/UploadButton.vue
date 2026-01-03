<template>
  <div class="upload-button-control">

    <button
      class="upload-btn"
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
    label: props.label,
    key: props.keyJoint,
    value: true
  })
  console.log(`Upload tremagiro info`)
}
</script>

<style scoped>
.upload-button-control{
  position: absolute; 
  display: flex;
  flex-direction: column;
}

.upload-btn{
  padding: 10px 16px;
  font-size: 16px;
  border-radius: 8px;
  background: #03288c;
  cursor: pointer;
  color: white;
}   

.upload-btn:active{
  background: #e0e0e0;
}
</style>