package com.tests.hooklayer

import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import com.tests.hooklayer.databinding.ActivityMainBinding

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        binding.sampleText.text = stringFromJNI()
    }
    external fun stringFromJNI(): String

    companion object {
        init {
            System.loadLibrary("fib_native")

            System.loadLibrary("hook_installer")
        }
    }
}