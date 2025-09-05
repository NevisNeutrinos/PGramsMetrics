from setuptools import setup, find_packages
import os
import subprocess

sys.path.insert(0, 'build/generated/python')  # include generated protobufs
setup(
    name="pgrams_metrics",
    version="0.1.0",
    packages=find_packages(where="python"),
    install_requires=["protobuf>=6.32.0"]
)
