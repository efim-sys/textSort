rm output.txt

echo "\n\n\n\n#### SORTED BY FRONT ####\n\n\n\n" >> output.txt
./a.out onegin.txt f >> output.txt

echo "\n\n\n\n#### SORTED BY END ####\n\n\n" >> output.txt
./a.out onegin.txt e >> output.txt

echo "\n\n\n\n#### DFEAULT ###\n\n\n" >> output.txt
cat onegin.txt >> output.txt