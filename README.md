# Magnum Moto Demo

基于 Magnum 引擎的 macOS 桌面 3D 摩托车展示 Demo。

## 功能

- Magnum + SDL2 + OpenGL 原生桌面窗口
- 3D 摩托车模型展示（GLB 格式），支持鼠标旋转和缩放
- Phong 光照渲染
- ImGui HUD 叠层（状态栏、速度显示）
- 自带摩托车模型（e-moto，CC0 授权）

## 依赖

项目通过 git submodule 引入核心依赖：

- `third_party/corrade`
- `third_party/magnum`
- `third_party/magnum-integration`
- `third_party/magnum-plugins`
- `third_party/imgui`

系统依赖：

- SDL2（macOS 可通过 `brew install sdl2` 安装）

## 构建

```bash
# 克隆项目（含 submodule）
git clone --recurse-submodules <repo-url>
cd magnum-moto

# 构建
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target magnum-car-demo
```

## 运行

```bash
./build/bin/magnum-car-demo
```

## 操作

- 鼠标左键拖拽：旋转视角
- 滚轮：缩放

## 模型来源

摩托车模型来自 [Poly Pizza](https://poly.pizza/)，CC0 授权，详见 `assets/emoto/ATTRIBUTION.md`。

## 已知限制

- 仅支持 macOS
- HUD 为工程向简单实现
- 材质和纹理保真度有限
