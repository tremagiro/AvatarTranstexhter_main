<template>
  <!-- 位置は親から渡された pos をそのまま使う（拡大縮小しても親基準で固定） -->
  <div class="pose-list-control">
    <label class="label">{{ label }}</label>

    <select
      class="listbox"
      v-model="localValue"
      :disabled="disabled"
      @change="onListChange"
    >
      <option
        v-for="opt in normalizedOptions"
        :key="String(opt.value)"
        :value="opt.value"
      >
        {{ opt.label }}
      </option>
    </select>

    <div class="buttons">
      <button
        class="btn"
        type="button"
        :disabled="disabled"
        @click="onButtonClick(buttonLeftAction)"
      >
        {{ buttonLeftLabel }}
      </button>

      <button
        class="btn"
        type="button"
        :disabled="disabled"
        @click="onButtonClick(buttonRightAction)"
      >
        {{ buttonRightLabel }}
      </button>
    </div>

    <!-- 追加: ボタン下のラベル＋リスト -->
    <div v-if="extraLabel || (extraOptions && extraOptions.length)" class="extra-block">
      <div class="extra-label">{{ extraLabel }}</div>

      <select
        class="extra-listbox"
        v-model="extraLocalValue"
        :disabled="disabled"
        @change="onExtraListChange"
      >
        <option
          v-for="opt in extraNormalizedOptions"
          :key="String(opt.value)"
          :value="opt.value"
        >
          {{ opt.label }}
        </option>
      </select>
    </div>

    <AddPoseDialog
      v-if="showAddPose"
      v-model:open="showAddPose"
      v-model:value="newPoseName"
      title="ポーズ名を入力"
      placeholder="ポーズ名(半角のみ入力可能)"
      @confirm="onAddPoseConfirm"
      @cancel="showAddPose = false"
    />
    <ConfirmDialog
      v-model:open="showConfirm"
      :title="ポーズの削除"
      :message="confirmMessage"
      @confirm="onConfirmResult"
    />
  </div>
</template>

<script setup>
import { computed, ref, watch } from 'vue'
import AddPoseDialog from './AddPoseDialog.vue'
import ConfirmDialog from './ConfirmDialog.vue'

/**
 * ListControl
 * - ラベル / リストボックス / 横並びボタン2つ
 * - 位置は親から pos で受け取り、そのまま absolute 配置
 * - リスト変更時・ボタン押下時に sendJson(payload) を呼ぶ
 */

const showAddPose = ref(false)
const newPoseName = ref('')
const showConfirm = ref(false)
const confirmMessage = ref('')


const props = defineProps({
  // 表示
  label: { type: String, default: '' },

  // リスト
  modelValue: { type: [String, Number], default: '' }, // v-model
  options: {
    // 文字列配列 or {label,value} の配列
    type: Array,
    default: () => [],
  },

  // 送信
  keyJoint: { type: String, default: '' },
  sendJson: { type: Function, default: null },

  // ボタン
  buttonLeftLabel: { type: String, default: '追加' },
  buttonRightLabel: { type: String, default: '削除' },
  buttonLeftAction: { type: String, default: 'addPose' },
  buttonRightAction: { type: String, default: 'deletePose' },

  // 状態
  disabled: { type: Boolean, default: false },

  // 追加（ボタン下のラベル＋リスト）
  extraLabel: { type: String, default: '' },
  extraModelValue: { type: [String, Number], default: '' },
  extraOptions: { type: Array, default: () => [] },
  extraKeyJoint: { type: String, default: '' },
})

const emit = defineEmits(['update:modelValue', 'update:extraModelValue', 'change', 'action'])

// props は直接変更できないのでローカルにミラー
const localValue = ref(props.modelValue)

// 追加リスト用（ボタン下）
const extraLocalValue = ref(props.extraModelValue)

watch(
  () => props.modelValue,
  (v) => {
    localValue.value = v
  }
)

watch(
  () => props.extraModelValue,
  (v) => {
    extraLocalValue.value = v
  }
)

// options を {label,value} 形式に正規化
const normalizedOptions = computed(() => {
  return (props.options || []).map((o) => {
    if (o && typeof o === 'object' && 'value' in o) {
      return {
        label: String(o.label ?? o.value),
        value: o.value,
      }
    }
    // string/number の配列
    return { label: String(o), value: o }
  })
})

const extraNormalizedOptions = computed(() => {
  return (props.extraOptions || []).map((o) => {
    if (o && typeof o === 'object' && 'value' in o) {
      return {
        label: String(o.label ?? o.value),
        value: o.value,
      }
    }
    return { label: String(o), value: o }
  })
})

function send(payload) {
  props.sendJson?.(payload)
  console.log('[ListControl] sendJson', payload)
}

function onListChange() {
  emit('update:modelValue', localValue.value)
  emit('change', localValue.value)

  console.log('[ListControl] list change', props.keyJoint, localValue.value)
  send({
    key: props.keyJoint,
    keyValue: localValue.value,
  })
}

function onExtraListChange() {
  // 親へ通知（選択するたびに送る）
  send({
    key: props.extraKeyJoint,
    keyValue: extraLocalValue.value,
  })

  // v-model 的に使いたい場合に備えて emit（既存 emits は変えず追加だけ）
  emit('update:extraModelValue', extraLocalValue.value)
  emit('change', extraLocalValue.value)
}

function onButtonClick(actionName) {
  emit('action', actionName)

  console.log('[ListControl] button click', actionName, localValue.value)
  if (actionName === 'addPose') {
    // ポーズ名入力ボックスを出す
    showAddPose.value = true
    return
  }else if(actionName === 'deletePose'){
    // 確認ダイアログを出す
    confirmMessage.value = `ポーズ「${localValue.value}」を削除してもよろしいですか？`
    showConfirm.value = true
  }else{
    send({
      key: actionName,
      keyValue: localValue.value, // 今選んでいる値も一緒に送る
    })
  }
}

function onAddPoseConfirm() {
  if (!newPoseName.value) {
    return
  }
  console.log('[ListControl] add pose confirm', newPoseName.value)
  send({
    key: 'addPose',
    keyValue: newPoseName.value,
  })
  showAddPose.value = false
  newPoseName.value = ''
}

function onConfirmResult(confirmed) {
  console.log('onConfirmResult', confirmed)
  if (confirmed === 'yes') {
    console.log('[ListControl] delete pose confirm', localValue.value)
    send({
      key: 'deletePose',
      keyValue: localValue.value,
    })
  }
  showConfirm.value = false
}
</script>

<style scoped>
.pose-list-control {
  box-sizing: border-box;
  display: flex;
  flex-direction: column;
  gap: 8px;

  padding: 12px;
  border-radius: 8px;
  border: 1px solid #e6e6e6;
  background: #bfdfee;
  box-shadow: 0 1px 2px rgba(0, 0, 0, 0.03);

  font-family: system-ui, -apple-system, "Segoe UI", Roboto, "Helvetica Neue", Arial;
}

.label {
  color: #000000;
  font-size: 15px;
  font-weight: bold;
}

.listbox {
  width: 100%;
  padding: 8px;
  border-radius: 6px;
  border: 1px solid #ccc;
  font-size: 15px;
  background: #fff;
}

.buttons {
  display: flex;
  gap: 10px;
}

.btn {
  flex: 1;
  padding: 8px 10px;
  border-radius: 8px;
  border: 1px solid #bbb;
  background: #fff;
  font-size: 14px;
  cursor: pointer;
}

.btn:disabled,
.listbox:disabled {
  opacity: 0.6;
  cursor: not-allowed;
}

.extra-block {
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.extra-label {
  color: #000000;
  font-size: 13px;
  font-weight: 600;
}

.extra-listbox {
  width: 100%;
  padding: 8px;
  border-radius: 6px;
  border: 1px solid #ccc;
  font-size: 15px;
  background: #fff;
  box-sizing: border-box;
}

.extra-listbox:disabled {
  opacity: 0.6;
  cursor: not-allowed;
}
</style>