from setuptools import find_packages, setup

package_name = 'server_object_py'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name+"/resource", ['resource/2.jpg']),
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
            'client_add = server_object_py.client_add:main',
            'server_add = server_object_py.server_add:main',
            #'face_detect_client = server_object_py.face_detect_client:main',
            #'face_detect_server = server_object_py.face_detect_server:main',
        ],
    },
)
