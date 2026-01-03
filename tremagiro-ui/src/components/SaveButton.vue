<template>
  <div class="save-button-control">

    <button
      class="save-btn"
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
  console.log(`Save tremagiro info`)
}
</script>

<style scoped>
.save-button-control{
  position: absolute; 
  display: flex;
  flex-direction: column;
}

.save-btn{
  padding: 10px 16px;
  font-size: 16px;
  border-radius: 8px;
  background: #0096ed;
  cursor: pointer;
  color: white;
}   

.save-btn:active{
  background: #e0e0e0;
}
</style>