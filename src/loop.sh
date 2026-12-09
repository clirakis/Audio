for i in $(seq 1 20); do
    echo "Iteration $i"
    ./TestPA || break
done