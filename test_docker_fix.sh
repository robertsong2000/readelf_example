#!/bin/bash

echo "测试docker容器目录问题..."

# 方法1: 使用docker exec的-w参数直接设置工作目录
echo "方法1测试:"
docker exec -it -w /download/code/readelf_example distracted_bardeen pwd

# 方法2: 修改bash_profile在容器内自动cd
echo "方法2测试 - 在容器内设置自动cd:"
docker exec -it distracted_bardeen bash -c "echo 'cd /download/code/readelf_example' >> ~/.bashrc && bash --login"

# 方法3: 直接执行命令后保持在该目录
echo "方法3测试 - 直接执行并保持:"
docker exec -it distracted_bardeen bash -c "cd /download/code/readelf_example && exec bash"