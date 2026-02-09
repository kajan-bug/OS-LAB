import matplotlib.pyplot as plt
languages = ['Python', 'C++', 'Java', 'Perl', 'Scala', 'Lisp']
usage = [10, 8, 6, 4, 2, 1]
plt.bar(languages, usage, label='Popularity')
plt.xlabel('Programming Languages')
plt.ylabel('Usage')
plt.title(' Roll No:70  Name: Kiran Joshi')
plt.xticks(languages)
plt.yticks([0, 2, 4, 6, 8, 10])
plt.legend()
plt.show()
