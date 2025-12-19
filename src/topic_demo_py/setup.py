from setuptools import find_packages, setup

package_name = 'topic_demo_py'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='ros2',
    maintainer_email='ros2@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
            'talker=topic_demo_py.talker:main',
            'listener=topic_demo_py.listener:main',
            'talker_stu=topic_demo_py.talker_stu:main',
            'listener_stu=topic_demo_py.listener_stu:main',
        ],
    },
)
