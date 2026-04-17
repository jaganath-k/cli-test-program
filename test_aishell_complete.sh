#!/bin/bash

echo "Creating test files..."
mkdir -p test_env
echo "File 1 content" > test_env/file1.txt
echo "File 2 content" > test_env/file2.txt
echo ".hidden content" > test_env/.hidden

echo -e "\n=== Testing commands ==="

echo "1. Testing ls:"
./aishell <<EOF
ls test_env
EOF

echo -e "\n2. Testing ls -a:"
./aishell <<EOF
ls test_env -a
EOF

echo -e "\n3. Testing cat:"
./aishell <<EOF
cat test_env/file1.txt test_env/file2.txt
EOF

echo -e "\n4. Testing cp:"
./aishell <<EOF
cp test_env/file1.txt test_env/file1_copy.txt
EOF

echo -e "\n5. Testing mv:"
./aishell <<EOF
mv test_env/file1_copy.txt test_env/renamed.txt
EOF

echo -e "\n6. Testing rm:"
./aishell <<EOF
rm test_env/renamed.txt
EOF

echo -e "\n7. Testing mkdir:"
./aishell <<EOF
mkdir test_env/newdir
EOF

echo -e "\n8. Testing touch:"
./aishell <<EOF
touch test_env/newfile.txt
EOF

echo -e "\n9. Cleanup..."
rm -rf test_env

echo "Test complete!"
