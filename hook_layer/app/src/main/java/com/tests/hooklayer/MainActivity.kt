package com.tests.hooklayer

import android.content.Context
import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import com.tests.hooklayer.databinding.ActivityMainBinding

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        onCreateMainActivity(applicationContext)

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        binding.sampleText.text = stringFromJNI()
    }
    external fun stringFromJNI(): String
    external fun onCreateMainActivity(context: Context)

    companion object {
        init {
            System.loadLibrary("fib_native")

            System.loadLibrary("hook_installer")
        }
    }
}