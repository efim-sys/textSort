rm output.txt

echo "\n\n\n\n#### ЭНЦИКЛОПЕДИЯ РУССКОЙ ЖИЗНИ ####\n\n\n\n" >> output.txt
./a.out onegin.txt f >> output.txt

echo "\n\n\n\n#### РЭП от mc Пушкина ####\n\n\n" >> output.txt
./a.out onegin.txt e >> output.txt

echo "\n\n\n\n#### Роман в стихах "Евгений Онегин" ###\n\n\n" >> output.txt
cat onegin.txt >> output.txt