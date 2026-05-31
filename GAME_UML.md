# 最差卡牌遊戲 - 架構圖

```mermaid
graph LR
    A[Game] --> B[BattleManager]
    B --> C[BattleEngine]
    B --> D[UI]
    C --> E[Player]
    C --> F[Monster]
    E --> G[warrior]
    B --> H[CardDatabase]
    D --> I[Card]
    H --> I
```

## 簡易架構

**主要類別:**
- Game: 主控制
- BattleManager: 管理戰鬥狀態  
- BattleEngine: 執行卡牌效果
- Player / warrior: 玩家角色
- Monster: 敵方
- UI: 用戶界面
- Card: 卡牌數據
- CardDatabase: 卡牌庫
