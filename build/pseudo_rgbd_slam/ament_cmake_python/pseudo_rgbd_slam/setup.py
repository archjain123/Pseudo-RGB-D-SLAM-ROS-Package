from setuptools import find_packages
from setuptools import setup

setup(
    name='pseudo_rgbd_slam',
    version='0.1.0',
    packages=find_packages(
        include=('pseudo_rgbd_slam', 'pseudo_rgbd_slam.*')),
)
